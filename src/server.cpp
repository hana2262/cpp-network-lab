#include <arpa/inet.h>
#include <cstdio>
#include <sys/socket.h>
#include <iostream>
#include <unistd.h>

#define BUF_SIZE 1024

int main() {
    int listener_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listener_fd == -1) {
        std::perror("socket");
        return 1;
    }

    sockaddr_in local_addr{};
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(18080);
    int result = inet_pton(AF_INET, "127.0.0.1", &local_addr.sin_addr);
    if (result != 1) {
        if (result == 0) {
            std::fputs("inet_pton：IPv4 地址文本无效\n", stderr);
        } else {
            std::perror("inet_pton");
        }
        close(listener_fd);
        return 1;
    }

    if (bind(listener_fd, reinterpret_cast<const sockaddr*>(&local_addr), sizeof(local_addr)) ==
        -1) {
        std::perror("bind");
        close(listener_fd);
        return 1;
    }

    if (listen(listener_fd, 5) == -1) {
        std::perror("listen");
        close(listener_fd);
        return 1;
    }

    // 输出重定向时也要在阻塞前显示等待提示。
    std::puts("服务器正在监听：127.0.0.1:18080");
    std::fflush(stdout);

    sockaddr_in peer_addr{};
    // 输入为地址缓冲区容量，成功返回后为对端地址的实际长度。
    socklen_t peer_addr_size = sizeof(peer_addr);
    // 没有待接入连接时阻塞在这里；成功后监听 fd 仍然有效。
    int connection_fd =
        accept(listener_fd, reinterpret_cast<sockaddr*>(&peer_addr), &peer_addr_size);
    if (connection_fd == -1) {
        std::perror("accept");
        close(listener_fd);
        return 1;
    }

    std::printf("监听 fd：%d\n", listener_fd);
    std::printf("连接 fd：%d\n", connection_fd);

    // TODO(N02)：在这里准备缓冲区并实现 recv 循环，区分正数、0 和 -1。
    // TODO(N02)：接收分支审查后，再实现按实际收到的字节数回发并检查 send 结果。
    bool sign = false; // 读取失败标志
    while(true) {
        char message[BUF_SIZE];
        ssize_t str_len = read(connection_fd, message, BUF_SIZE);
        if(str_len > 0) {
            std::cout << "[服务器]接收到信息，来自客户端fd" << connection_fd 
                      << ": " << str_len << std::endl;
            ssize_t sent_len = 0;
            while(sent_len < str_len) {
                ssize_t written = send(connection_fd, message + sent_len, str_len - sent_len, MSG_NOSIGNAL);
                if(written > 0) {
                    sent_len += written;
                } else if(written == -1) {
                    std::perror("send");
                    sign = true;
                    break;
                } else if(written == 0) {
                    std::cout << "写入未取得进展" << std::endl;
                    sign = true;
                    break;
                }
            }
            if(sign) {
                break;
            }
        } else if(str_len == 0) {
            std::cout << "[服务器]客户端fd" << connection_fd 
                      << "断开与本机的连接 " << std::endl;
            break;
        } else {
            std::perror("read");
            sign = true;
            break;
        }
    }
    

    close(connection_fd);
    close(listener_fd);
    return sign ? 1 : 0;
}
