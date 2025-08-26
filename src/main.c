#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/types.h> 
#include <conc/chainstr.h>
#include <reader/reader.h>

#define PORT 42069
#define MAX 80
#define SA struct sockaddr

int main(void)
{
  chain_string cs;

  chanstr_init(&cs);

  int sockfd, connfd;
  struct sockaddr_in serv_address, cli;

  bzero(&serv_address, sizeof(serv_address));

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if(sockfd < 0) {
    perror("socket init failed");
    exit(1);
  }

  serv_address.sin_family = AF_INET;
  serv_address.sin_addr.s_addr = htonl(INADDR_ANY);
  serv_address.sin_port = htons(42069);

  if(bind(sockfd, (SA*)&serv_address, sizeof(serv_address)) != 0) {
    perror("binding socket failed!");
    close(sockfd);
    exit(1);
  }

  if(listen(sockfd, 5) != 0) {
    perror("server accept failed");
    close(sockfd);
    exit(1);
  }

  while(1) {
    socklen_t len = sizeof(cli);
    connfd = accept(sockfd, (SA*)&cli, &len);

    if(connfd < 0) {
      perror("server accept failed!");
      close(sockfd);
      exit(1);
    }else {
      store(connfd, &cs);
      fetch(&cs);
    }
  }

  close(sockfd);
  return 0;
}
