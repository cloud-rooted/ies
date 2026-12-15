
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd, port;
    char buffer[1024];
    struct sockaddr_in server;

    // Create TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("Socket creation failed");
        exit(1);
    }

    // Enter server port number
    printf("Enter server port number: ");
    scanf("%d", &port);
    getchar();

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server,
                sizeof(server)) < 0)
    {
        perror("Connection failed");
        exit(1);
    }

    printf("Connected to Echo Server.\n");

    while (1)
    {
        printf("Enter message (exit to quit): ");
        fgets(buffer, sizeof(buffer), stdin);

        if (send(sockfd, buffer, strlen(buffer), 0) < 0)
            break;

        if (strncmp(buffer, "exit", 4) == 0)
            break;

        int n = recv(sockfd, buffer, sizeof(buffer) - 1, 0);

        if (n <= 0)
            break;

        buffer[n] = '\0';

        printf("Echo from Server: %s", buffer);
    }

    close(sockfd);
    return 0;
}
