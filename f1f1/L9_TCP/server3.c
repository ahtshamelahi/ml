#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    short s1, s2;
    struct sockaddr_in serv_addr, cli_addr;
    int n;

    if (argc < 2) {
        fprintf(stderr, "ERROR, no port provided\n");
        exit(1);
    }
    
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) 
        error("ERROR opening socket");
        
    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = atoi(argv[1]);
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = portno; 

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");
        
    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    
    while(1)
    {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) 
            error("ERROR on accept");
            
        n = read(newsockfd, &s1, sizeof(short));
        if (n < 0) 
            error("ERROR reading from socket");
            
        printf("I got : %d\n", s1);
        s2 = ntohs(s1);
        printf("This in local byte ordering is %d\n", s2);
        ++s2;
        s2 = htons(s2);
        
        n = write(newsockfd, &s2, sizeof(short));
        if (n < 0) 
            error("ERROR writing to socket");
            
        close(newsockfd);
    }
    return 0;
}