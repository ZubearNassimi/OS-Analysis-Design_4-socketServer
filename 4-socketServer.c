/* Server Process */
#include <stdio.h>
#include<unistd.h>
#include <ctype.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>


#define SIZE sizeof(struct sockaddr_in)

int newsockfd;

int main()
{
  int sockfd;
  char c;
  struct sockaddr_in server = {AF_INET, 7000, INADDR_ANY};
  
  /* setup the transport end point */
  if((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
  {
    perror("socket call failed\n");
    exit(1);
  } 
  
  // bind address at the end point
  if(bind(sockfd, (struct sockaddr *)&server, SIZE) == -1)
  {
    perror("bind call failed\n");
    exit(1);
  }
  
  // start listening to incoming connections
  if(listen(sockfd, 5) == -1)
  {
    perror("listen call failed\n");
    exit(1);
  }
  
  for (;;)
  {
    // accept a connection
    if( (newsockfd = accept(sockfd, NULL, NULL)) == -1)
    {
      perror("accept call failed\n");
      exit(1);
    }
    
    // spawn a child to deal with the connection
    if( fork() == 0)
    {
      while(recv(newsockfd, &c, 1, 0) > 0)
      {
        c = toupper(c);
        send(newsockfd, &c, 1, 0); 
      }
      // close socket and terminate child process when client stops sending
      close(newsockfd);
      exit(0);
    }
    // parent doesn't need the socket
    close(newsockfd);

  }
}


























