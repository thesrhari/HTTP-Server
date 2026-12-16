#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 4221

int main(){
    int server_fd, client_fd;
    int opt = 1;
    char buffer[1024] = {0};
    const char *reply = "Hello from server";

    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_fd, (struct sockaddr*)&addr, len);
    listen(server_fd, 10);

    printf("Server listening on port %d...\n", PORT);

    while (1){
        client_fd = accept(server_fd, NULL, NULL);
        memset(buffer, 0, sizeof(buffer));
        
        recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        printf("Client connected!\nReceived: %s\n", buffer);
    
        send(client_fd, reply, strlen(reply), 0);
    
        close(client_fd);
    }

    close(server_fd);

    return 0;
}