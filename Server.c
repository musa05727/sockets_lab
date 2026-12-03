/**********************************************
*  Filename: TCP Server.c
*  Description: Basic TCP comms
*  Author: Musa Abdul Hamid
*  Date: 3/7/2024
*  Note: 
*        ./Client
*        ./Server
* need to add account number functionality, need transcript log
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
#include <errno.h>
#include <time.h>
// define some constants 
#define MAX 512
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1 " //"127.0.0.1" $hostname -I
#define BUFLEN 512
#define SERVER_PORT 1234


typedef struct{
  float balance; 
  int account_number; 
}Accounts; 
Accounts accounts[15]; 
char line[BUFLEN];
struct sockaddr_in server_addr, client_addr;
int mysock, csock, r, len, n;

int server_init();
int is_valid_integer(const char *str);
int find_account(int account_num); 
int main (void)
{
  FILE *fp = fopen("transcript.txt", "w");
  if(fp == NULL){
    exit(EXIT_FAILURE); 
  }
  time_t now; 
  int index = 0; 
  int found;
  int account_num; 
  char line[MAX];
  //float balance = 0;  
  server_init();
  while (1) //Try to accept a client request
  {
    printf("server: accepting new connection ...\n");
    len = sizeof(client_addr);
    csock = accept(mysock, (struct sockaddr *)&client_addr, &len);
    if (csock < 0)
    {
      printf("server accept error \n");
    }
    printf("server accepted a client connection from \n");
    //printf("Client: IP= %s port=%d", inet_ntoa(client_addr.sin_addr.s_addr), ntohs(client_addr.sin_port));
    printf("Client: IP= %s port=%d \n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
  
  while(1)
  {
    now = time(NULL); 
    //n = read(csock, line, MAX);
    n = recvfrom(csock, line, MAX, 0, NULL, NULL);
    if (n == 0)
    {
      printf("server client died, server loops\n");
      close(csock);
      break;
    }
    // show the string
    //printf("server read %s\n", line);
    // write back to client
    //n = write(csock, line, MAX);
    char *token = strtok(line, " "); 
    char *token2 = strtok(NULL, " "); 
    float num; 
    if(token2 != NULL){
      num = atof(token2); 
    } 
    char response[512]; 
    if(token2 == NULL){
      //user entered an account number
      if(is_valid_integer(token)){
        account_num = atoi(token); 
        //found = find_account(account_num); 
        //not found
        if(find_account(account_num) == -1){
          if(index < 15){
            accounts[index].account_number = account_num; 
            accounts[index].balance = 0; 
            index++;
          }
        }
      }else{
        //user entered balance
        if(strcmp(token, "balance") == 0){
          sprintf(response, "Server response: Current balance: %.2f", 
            accounts[find_account(account_num)].balance); 
          strcpy(line, response); 
        }
      }
    }else{
      found = find_account(account_num); 
      if(strcmp(token, "withdraw") == 0){
        if(num > accounts[found].balance){
          sprintf(response, "Server response: Withdrawal of $%.2f unsucessful. Balance : %.2f", num, 
            accounts[found].balance); 
          strcpy(line, response); 
          
        }else{ 
          accounts[found].balance -= num; 
          sprintf(response, "Server response: Withdrawal of $%.2f sucessful. Balance : %.2f", num, 
            accounts[found].balance); 
          strcpy(line, response); 
          fprintf(fp, "%s", ctime(&now)); 
          fprintf(fp, "Account: %d - Withdrawal of $%.2f successful. New balance: %.2f\n", 
            accounts[found].account_number, num, accounts[found].balance); 
          fflush(fp);
          
        }
      }else if(strcmp(token , "deposit") == 0){
        accounts[found].balance += num; 
        sprintf(response, "Server response: Deposit of $%.2f sucessful. Balance : %.2f", num,
           accounts[found].balance); 
        strcpy(line, response); 
        fprintf(fp, "%s", ctime(&now)); 
        fprintf(fp, "Account: %d - Deposit of $%.2f successful. New balance: %.2f\n", 
            accounts[found].account_number, num, accounts[found].balance); 
        fflush(fp); 
        
      }
      
    }
    if(strcmp(token, "exit")){
      n = sendto(csock, line, MAX, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
    }
    
  }
   
  }
  fclose(fp);  
  return 0;
}

int server_init()
{
  printf("create stream socket\n");
  mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (mysock < 0)
  {
    printf("socket call failed\n");
  }
  printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(SERVER_PORT);
  printf("bind the socket");
  r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("bind failed\n");
  }
  printf("server is listening  ...\n");
  listen(mysock, 5); // queue length of 5
  printf("server init done\n");
}

int is_valid_integer(const char *str) {
    if (str == NULL || *str == '\0') {
        return 0;
    }

    char *endptr;
    errno = 0; 

    strtol(str, &endptr, 10);
    if (errno == ERANGE) {
        return 0;
    }

    return (endptr != str) && (*endptr == '\0');
}

int find_account(int account_num){
  for(int i = 0; i<15; i++){
    if(accounts[i].account_number == account_num){
      return i; 
    }
  }
  return -1; 
}
