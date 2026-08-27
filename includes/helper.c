#include "helper.h"

int send_all(int fd, const void *buf, size_t len)
{
    size_t sent = 0;

    while (sent < len)
    {
        ssize_t n = send(fd,
                         (const char *)buf + sent,
                         len - sent,
                         0);

        if (n < 0)
        {
            if (errno == EINTR)
                continue;

            return -1;
        }

        if (n == 0)
            return -1;

        sent += n;
    }

    return 0;
}

ssize_t recv_all(int fd, void *buffer, size_t size)
{
    size_t received = 0;

    while (received < size)
    {
        ssize_t n = recv(
            fd,
            (char *)buffer + received,
            size - received,
            0);

        if (n == 0)
        {
            return 0; // connection closed
        }

        if (n < 0)
        {
            if (errno == EINTR)
                continue;

            return -1;
        }

        received += n;
    }

    return received;
}