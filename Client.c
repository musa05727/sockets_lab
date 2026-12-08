/**********************************************
*  Filename: TCP Client.c
*  Description: Basic TCP comms
*  Author: Bob Turney
*  Date: 3/7/2024
*  Note: gcc -o Client Client.c
*        ./Client
*        ./Server
***********************************************/  

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
// define some constants 
#define MAX 512
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1" //"127.0.0.1" $hostname -I
#define BUFLEN 512
#define SERVER_PORT 1234

char line[BUFLEN];
struct sockaddr_in server_addr;
int sock, r;

int client_init();

int main (void)
{
  
  int count = 0; 
  char line[MAX], ans[MAX];
  client_init();
  while (strcmp(line,"exit")) // processing loop
  {
    if(count == 0){
      printf("Enter account number: "); 
      fgets(line, MAX, stdin);
      line[strlen(line)-1] = 0;
      write(sock, line, MAX);
      read(sock, ans, MAX);
      count ++; 
    }
    printf("Enter command(withdraw <amount>, deposit <amount>, balance, exit): "); 
    //bzero(line, MAX);
    fgets(line, MAX, stdin);
    line[strlen(line)-1] = 0; //remove the \n
    if(strcmp(line, "exit")){ 
      write(sock, line, MAX);
      //printf("client wrote %s\n", line);
      read(sock, ans, MAX);
      printf("%s\n", ans);
    }
    /*n = write(sock, line, MAX);
    //printf("client wrote %s\n", line);
    n = read(sock, ans, MAX);
    printf("%s\n", ans);*/
  }
  
  return 0;
}

int client_init()
{
  printf("create stream socket\n");
  sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (sock < 0)
  {
    printf("socket call failed\n");
  }
  printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  //server_addr.sin_addr.s_addr = htonl(SERVER_PORT);
  server_addr.sin_port = htons(SERVER_PORT);
  printf("connect to server");
  r = connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("connect failed\n");
    return 1;
  }
  printf("connected ok  ...\n");
  
  printf("client init done\n");
  return 0; 
}