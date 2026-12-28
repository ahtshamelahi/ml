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
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    short s1, s2;
    short *sptr;
    unsigned char *byte_ptr;

    /* Boilerplate network setup */
    if (argc < 3) {
       fprintf(stderr,"usage %s hostname port\n", argv[0]);
       exit(0);
    }
    portno = atoi(argv[2]);
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");
    
    server = gethostbyname(argv[1]);
    if (server == NULL) {
        fprintf(stderr,"ERROR, no such host\n");
        exit(0);
    }
    
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr, (char *)&serv_addr.sin_addr.s_addr, server->h_length);
    serv_addr.sin_port = portno; 

    /* Code resuming from the images provided */
    //printf("h_addr: %s\n", inet_ntoa(serv_addr.sin_addr));
    if (connect(sockfd,(struct sockaddr *) &serv_addr,sizeof(serv_addr)) < 0) 
        error("ERROR connecting");
        
    s1 = 256;
    sptr = &s1;
    byte_ptr = (unsigned char *)&s1;
    
    printf("Value of s1 is %d and address is %p\n", s1, sptr);
    printf("Value at 1st byte is %u and address is %p\n", byte_ptr[0], byte_ptr);
    printf("Value at 2nd byte is %u and address is %p\n", byte_ptr[1], byte_ptr+1);
    
    s1 = htons(s1);
    printf("Value of s1 in big endian is %d\n", s1);
    printf("Value of s1 is %d and address is %p\n", s1, sptr);
    printf("Value at 1st byte is %u and address is %p\n", byte_ptr[0], byte_ptr);
    printf("Value at 2nd byte is %u and address is %p\n", byte_ptr[1], byte_ptr+1);

    n = write(sockfd,&s1,sizeof(short));
    
    if (n < 0) 
         error("ERROR writing to socket");
         
    n = read(sockfd,&s2,sizeof(short));
    if (n < 0) 
         error("ERROR reading from socket");
         
    printf("I got %d from server\n",s2);
    close(sockfd);
    
    return 0;
}