
#include "server.h"

int server(int port)
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("Socket");
        return 0;
    }
    struct sockaddr_in server_addr = {
        .sin_addr = INADDR_ANY,
        .sin_family = AF_INET,
        .sin_port = htons(port)};
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(server_fd, (const struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Bind");
        return 0;
    }
    if (listen(server_fd, 10) != 0)
    {
        perror("Listen");
        return 0;
    }
    int epoll_fd = epoll_create1(0);
    int MAX_EVENTS = 100;
    int MAX_CONNECTIONS = 100;
    int connections[MAX_CONNECTIONS];
    for (int i = 0; i < MAX_CONNECTIONS; i++)
        connections[i] = -1;
    struct epoll_event server_event = {
        .events = EPOLLIN | EPOLLRDHUP,
    };
    server_event.data.fd = server_fd;
    struct epoll_event events[MAX_EVENTS];
    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &server_event);
    while (1)
    {
        int n_of_events = epoll_wait(epoll_fd, (struct epoll_event *)&events, MAX_EVENTS, -1);
        for (int i = 0; i < n_of_events; i++)
        {
            struct epoll_event current_event = events[i];
            if (current_event.events & EPOLLRDHUP)
            {
                close(current_event.data.fd);
                epoll_ctl(epoll_fd, EPOLL_CTL_DEL, current_event.data.fd, NULL);
                // delete connection
                for (int i = 0; i < MAX_CONNECTIONS; i++)
                {
                    if (connections[i] == current_event.data.fd)
                    {
                        connections[i] = -1;
                        break;
                    }
                }
                continue;
            }
            if (current_event.data.fd == server_fd)
            {
                struct sockaddr_in client_addr;
                int client_addr_size = sizeof(client_addr);
                int client = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_size);
                struct epoll_event client_event = {
                    .events = EPOLLIN,
                    .data.fd = client,
                };
                epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client, &client_event);
                // delete connection
                for (int i = 0; i < MAX_CONNECTIONS; i++)
                {
                    if (connections[i] == -1)
                    {
                        connections[i] = client;
                        break;
                    }
                }
            }
            else
            {
                // Clients
                char data[66000];
                int client = current_event.data.fd;
                int n = recv(client, data, sizeof(data) - 1, 0);
                if (n == 0)
                {
                    // Call Close Client
                    close(client);
                    epoll_ctl(epoll_fd, EPOLL_CTL_DEL, client, NULL);
                    // delete connection
                    for (int i = 0; i < MAX_CONNECTIONS; i++)
                    {
                        if (connections[i] == current_event.data.fd)
                        {
                            connections[i] = -1;
                            break;
                        }
                    }
                    continue;
                }
                for (int i = 0; i < MAX_CONNECTIONS; i++)
                {
                    if (connections[i] != -1 && connections[i] != client)
                    {
                        send_all(connections[i], data, n);
                    }
                }
            }
        }
    }
    return 0;
}