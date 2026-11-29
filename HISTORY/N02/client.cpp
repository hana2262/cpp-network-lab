#include <arpa/inet.h>
#include <cstdio>
#include <sys/socket.h>
#include <cstring>
#include <iostream>
#include <unistd.h>

#define BUF_SIZE 1024

int main() {
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd == -1) {
        std::perror("socket");
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(18080);
    int result = inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    if (result != 1) {
        if (result == 0) {
            std::fputs("inet_pton：IPv4 地址文本无效\n", stderr);
        } else {
            std::perror("inet_pton");
        }
        close(client_fd);
        return 1;
    }

    if (connect(client_fd, reinterpret_cast<const sockaddr*>(&server_addr), sizeof(server_addr)) ==
        -1) {
        std::perror("connect");
        close(client_fd);
        return 1;
    }

    std::puts("[客户端] 成功与server建立TCP连接\n");
    while(true) {
        char send_message[BUF_SIZE];
        bzero(send_message, sizeof(send_message));
        scanf("%s", send_message);
        ssize_t str_len = std::strlen(send_message);
        ssize_t sent_len = 0;
        while(sent_len < str_len) {
            ssize_t written = send(client_fd, send_message + sent_len, str_len - sent_len, MSG_NOSIGNAL);
            if(written > 0) {
                sent_len += written;
            } else if(written == -1) {
                std::perror("send");
                close(client_fd);
                return 1;
            } else if(written == 0) {
                std::cout << "写入未取得进展" << std::endl;
                close(client_fd);
                return 1;
            }
        }

        char read_message[BUF_SIZE];
        bzero(read_message, sizeof(read_message));
        ssize_t received_len = 0;
        while(received_len < str_len) {
            ssize_t red = read(client_fd, read_message + received_len, str_len - received_len);
            if(red > 0) {
                received_len += red;
            } else if(red == -1) {
                std::perror("read");
                close(client_fd);
                return 1;
            } else if(red == 0) {
                std::cout << "回显尚未收齐，对端已结束发送" << std::endl;
                close(client_fd);
                return 1;
            }
        }

        std::cout << "[客户端] 回显：";
        std::cout.write(read_message, received_len);
        std::cout << std::endl;
    }

    close(client_fd);
    return 0; // TODO(N02)：实现后按正常结束或错误决定退出码。
}
