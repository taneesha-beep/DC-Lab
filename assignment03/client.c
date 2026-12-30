#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define port 8080
#define buffer_size 1024

int main()
{
    int sock;
    struct sockaddr_in server_addr;
    char buffer[buffer_size];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
        exit(1);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        exit(1);

    fgets(buffer, buffer_size, stdin);

    send(sock, buffer, strlen(buffer), 0);

    int bytes = recv(sock, buffer, buffer_size - 1, 0);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';
        printf("%s", buffer);
    }

    close(sock);

    return 0;
}
