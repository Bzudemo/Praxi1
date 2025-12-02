#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>

struct sockaddr_in derive_sockaddr(const char* host, const char* port) {
    struct addrinfo hints = { .ai_family = AF_INET, .ai_socktype = SOCK_STREAM };
    struct addrinfo *res;

    if (getaddrinfo(host, port, &hints, &res) != 0) {
        perror("getaddrinfo failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr = *((struct sockaddr_in*)res->ai_addr);
    freeaddrinfo(res);
    return addr;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <host> <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    printf("starting TCP server\n");
    printf("HOST: %s\n", argv[1]);
    printf("PORT: %s\n", argv[2]);

    const char* host = argv[1];
    const char* port = argv[2];

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    /*
    int optval = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof optval);
    */
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr = derive_sockaddr(host, port);

    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr) ) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }else {
        printf("socket bind successful\n");
    }

    if (listen(sockfd, 10) < 0) {
        perror("listen failed\n");
        exit(EXIT_FAILURE);
    }

    printf("TCP server listening on %s:%s\n", host, port);
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    int client_sock = accept(sockfd, (struct sockaddr*)&client_addr, &client_len);

    while (1) {
    }
    close(client_sock);
    close(sockfd);
    return 0;
}
