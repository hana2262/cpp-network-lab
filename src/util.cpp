#include "util.h"

#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <sys/socket.h>
#include <fcntl.h>

void errif(bool condition, const char* message) {
    if (condition) {
        std::perror(message);
        std::exit(EXIT_FAILURE);
    }
}

void send_all(int fd, const char* data, std::size_t length) {
    std::size_t sent_len = 0;
    while (sent_len < length) {
        // 发送剩余数据，并处理返回结果
        ssize_t written = send(fd, data + sent_len, length - sent_len, MSG_NOSIGNAL);
        if(written > 0) {
            sent_len += written;
        } else if(written == -1) {
            errif(written == -1, "send");
        } else if(written == 0) {
            std::cout << "写入未取得进展" << std::endl;
            std::exit(EXIT_FAILURE);
        }
    }
}

void set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL);
    errif(flags == -1, "fcntl");
    flags = flags | O_NONBLOCK;
    errif(fcntl(fd, F_SETFL, flags) == -1, "fcntl");
}
