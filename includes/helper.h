#include <sys/socket.h>
#include <errno.h>

int send_all(int fd, const void *buf, size_t len);
ssize_t recv_all(int fd, void *buffer, size_t size);