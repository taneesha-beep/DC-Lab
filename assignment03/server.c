#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define port 8080
#define buffer_size 1024

void *handle_client(void *arg)
{
    int client_socket = *(int *)arg;
    char buffer[buffer_size];
    int bytes;

    free(arg);

    while ((bytes = recv(client_socket, buffer, buffer_size - 1, 0)) > 0)
    {
        buffer[bytes] = '\0';
        printf("%s", buffer);
        send(client_socket, buffer, bytes, 0);
    }

    close(client_socket);
    return NULL;
}

int main()
{
    int server_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;
    pthread_t tid;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0)
        exit(1);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        exit(1);

    if (listen(server_fd, 5) < 0)
        exit(1);

    while (1)
    {
        addr_len = sizeof(client_addr);

        client_socket = accept(server_fd,
                               (struct sockaddr *)&client_addr,
                               &addr_len);

        if (client_socket < 0)
            continue;

        int *socket_ptr = malloc(sizeof(int));
        *socket_ptr = client_socket;

        pthread_create(&tid, NULL, handle_client, socket_ptr);
        pthread_detach(tid);
    }

    close(server_fd);
    return 0;
}