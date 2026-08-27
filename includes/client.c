#include "client.h"
int poll_fd = -1;

int client1 = -1;
int tapfd = -1;

#define HANDLERSIZE 1000


typedef void (*handler_poll)(int fd, int events);

struct handler
{
    int fd;
    void *handler;
};
struct handler handlers1[HANDLERSIZE];

static void init_poll()
{
    if (poll_fd < 0)
    {
        poll_fd = epoll_create1(0);
        for (int i = 0; i < HANDLERSIZE; i++)
        {
            handlers1[i].fd = -1;
        }
    }
}

static void add_poll(int fd, void *handler)
{
    init_poll();
    for (int i = 0; i < HANDLERSIZE; i++)
    {
        if (handlers1[i].fd < 0)
        {
            handlers1[i].fd = fd;
            handlers1[i].handler = handler;

            struct epoll_event event = {
                .data.fd = fd,
                .events = EPOLLIN,
            };
            epoll_ctl(poll_fd, EPOLL_CTL_ADD, fd, &event);
            break;
        }
    }
}

static void remove_poll(int fd)
{
    init_poll();
    for (int i = 0; i < HANDLERSIZE; i++)
    {
        if (handlers1[i].fd == fd)
        {
            epoll_ctl(poll_fd, EPOLL_CTL_DEL, fd, NULL);
            handlers1[i].fd = -1;
            break;
        }
    }
}

static void start_poll()
{
    while (1)
    {
        struct epoll_event events[100];
        int n = epoll_wait(poll_fd, events, 100, -1);
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < HANDLERSIZE; j++)
            {
                if (handlers1[j].fd == events[i].data.fd)
                {
                    handler_poll handler = handlers1[j].handler;
                    handler(events[i].data.fd, events[i].events);
                }
            }
        }
    }
}

static void handler_connection(int fd, int events)
{
    uint32_t size;

    if (recv_all(client1, &size, sizeof(size)) <= 0)
    {
        return;
    }

    size = ntohl(size);

    if (size > 65535)
    {
        return;
    }

    char data[65535];

    if (recv_all(client1, data, size) <= 0)
    {
        return;
    }

    write(tapfd, data, size);
}

static void handler_std(int fd, int events)
{
    char data[66000];
    int n = read(tapfd, data, 66000);
    uint32_t size = htonl(n);

    send_all(client1, &size, sizeof(size));
    send_all(client1, data, n);
}

int client(char *ip, int port)
{
    client1 = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server = {
        .sin_port = htons(port),
        .sin_family = AF_INET,
    };
    if (inet_pton(AF_INET, ip, &server.sin_addr) < 0)
    {
        perror("Inet PTON failed");
        return 0;
    }

    if (connect(client1, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Connect");
        return 0;
    }

    tapfd = open("/dev/net/tun", O_RDWR);
    if (tapfd < 0)
    {
        perror("Failed to open the dev file");
        return 1000;
    }
    printf("Openning success\n");
    struct ifreq myif;
    myif.ifr_flags = IFF_TUN | IFF_NO_PI;
    strcpy(myif.ifr_name, "tun%d");
    if (ioctl(tapfd, TUNSETIFF, &myif) < 0)
    {
        perror("Cannot set the IOCTL");
    }

    add_poll(tapfd, handler_std);
    add_poll(client1, handler_connection);
    start_poll();

    return 0;
}