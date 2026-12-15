
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    int sockfd, newsockfd, port;
    char buffer[1024];
    struct sockaddr_in server, client;
    socklen_t len;

    // Create TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("Socket creation failed");
        exit(1);
    }

    // Get user-defined port number
    printf("Enter port number: ");
    scanf("%d", &port);

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    // Bind socket
    if (bind(sockfd, (struct sockaddr *)&server,
             sizeof(server)) < 0)
    {
        perror("Bind failed");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    printf("Echo Server waiting on port %d...\n", port);

    // Iterative server
    while (1)
    {
        len = sizeof(client);

        // Accept client connection
        newsockfd = accept(sockfd,
                    (struct sockaddr *)&client, &len);

        if (newsockfd < 0)
        {
            perror("Accept failed");
            continue;
        }

        printf("Client connected.\n");

        // Receive and echo messages
        while (1)
        {
            int n = recv(newsockfd, buffer,
                         sizeof(buffer), 0);

            if (n <= 0)
                break;

            send(newsockfd, buffer, n, 0);
        }

        printf("Client disconnected.\n");
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}
