#define __SERVER__

#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <sys/epoll.h>
#include "my_lib.h"


#define PORT 8080
#define MAX_CLIENTS 96


int main(void)
{
    int server_fd, new_socket, epoll_fd;
    struct sockaddr_in address;
    struct epoll_event event;
    struct epoll_event events[MAX_CLIENTS];
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Creating socket

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Binding IPv4 address and port to socket

    if (bind(server_fd, (struct sockaddr*)&address,sizeof(address))== -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    set_nonblock(server_fd);   

    epoll_fd = epoll_create1(0); 
    event.events = EPOLLIN | EPOLLET;
    event.data.fd = server_fd;

    epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_fd, &event);

    for(;;){
        int nfds = epoll_wait(epoll_fd, events, MAX_CLIENTS, -1);

        for(int fd = 0; fd < nfds; fd++){
            if(events[fd].data.fd == server_fd){
                // TODO: Accept new client
            }
            else{
                // TODO: Handle client's data
            }
        }
    }
    
    if(close(server_fd) == -1 || close(epoll_fd)){
        perror("close()");
    }
    

    return 0;
}