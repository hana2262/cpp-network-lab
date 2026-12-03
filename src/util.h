#ifndef CPP_NETWORK_LAB_UTIL_H
#include <cstddef>
#define CPP_NETWORK_LAB_UTIL_H

// 条件成立时报告系统调用错误并结束进程；紧接相关调用使用，保留其 errno。
void errif(bool condition, const char* message);

void send_all(int fd, const char* data, std::size_t length);

void set_nonblocking(int fd);

#endif
