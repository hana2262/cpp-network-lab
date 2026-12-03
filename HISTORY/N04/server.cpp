#include "util.h"

#include <arpa/inet.h>
#include <cerrno>
#include <cstdio>
#include <sys/socket.h>
#include <sys/epoll.h>
#include <iostream>
#include <unistd.h>
#include <vector>

#define BUF_SIZE 1024
#define MAX_EVENTS 16

int main() {
    int listener_fd = socket(AF_INET, SOCK_STREAM, 0);
    errif(listener_fd == -1, "socket");
    set_nonblocking(listener_fd);

    sockaddr_in local_addr{};
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(18080);
    int result = inet_pton(AF_INET, "127.0.0.1", &local_addr.sin_addr);
    errif(result == -1, "inet_pton");
    if (result == 0) {
        std::fputs("inet_pton：IPv4 地址文本无效\n", stderr);
        close(listener_fd);
        return 1;
    }

    errif(bind(listener_fd, reinterpret_cast<const sockaddr*>(&local_addr), sizeof(local_addr)) == -1,
          "bind");

    errif(listen(listener_fd, 5) == -1, "listen");

    int epoll_fd = epoll_create1(0);
    errif(epoll_fd == -1, "epoll");

    epoll_event event{};
    event.events = EPOLLIN | EPOLLET;
    event.data.fd = listener_fd;
    errif(epoll_ctl(epoll_fd, EPOLL_CTL_ADD, listener_fd, &event) == -1, "epoll_ctl");

    // 输出重定向时也要在阻塞前显示等待提示。
    std::puts("服务器正在监听：127.0.0.1:18080");
    std::fflush(stdout);

    std::vector<epoll_event> ready_events(MAX_EVENTS);

    while(true) {
        int ready_count = epoll_wait(epoll_fd, ready_events.data(), MAX_EVENTS, -1);
        errif(ready_count == -1, "epoll_wait");

        for(int i = 0; i < ready_count; ++i) {
            int fd = ready_events[i].data.fd;
            if(fd == listener_fd) {
                while(true) {
                    sockaddr_in peer_addr{};
                    // 每次接入前重设容量，成功返回后为对端地址的实际长度。
                    socklen_t peer_addr_size = sizeof(peer_addr);
                    int connection_fd =
                        accept(listener_fd, reinterpret_cast<sockaddr*>(&peer_addr), &peer_addr_size);
                    if(connection_fd == -1 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
                        // 当前接入队列已取空，保留监听 fd，退出接入循环。
                        break;
                    }
                    errif(connection_fd == -1, "accept");

                    event.data.fd = connection_fd;
                    errif(epoll_ctl(epoll_fd, EPOLL_CTL_ADD, connection_fd, &event) == -1, "epoll_ctl");

                    set_nonblocking(connection_fd);

                    std::printf("监听 fd：%d\n", listener_fd);
                    std::printf("连接 fd：%d\n", connection_fd);
                }
            } else {
                char message[BUF_SIZE];
                while(true) {
                    ssize_t str_len = read(fd, message, BUF_SIZE);
                    if(str_len > 0) {
                        std::cout << "[服务器]接收到信息，来自客户端fd" << fd
                                << ": ";
                        std::cout.write(message, str_len);
                        std::cout << std::endl;
                        send_all(fd, message, static_cast<std::size_t>(str_len));
                    } else if(str_len == 0) {
                        std::cout << "[服务器]客户端fd" << fd
                                << "断开与本机的连接 " << std::endl;
                        close(fd);
                        break;
                    } else if(str_len == -1 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
                        // 当前没有数据，保留连接，处理完本批事件后再等待。
                        break;
                    } else {
                        std::perror("read");
                        close(fd);
                        break;
                    }
                }
            }
        }
    }

    close(listener_fd);
    close(epoll_fd);
}
