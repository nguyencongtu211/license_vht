#include<stdio.h>
#include<time.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<stdlib.h>
#include<unistd.h>
int main(){
    int client_fd;
    client_fd=socket(AF_INET,SOCK_STREAM,0);
    if(client_fd<0){
        perror("ko tao dc socket");
        exit(0);
    }
    struct sockaddr_in addr_cl;
   

    addr_cl.sin_family=AF_INET;
    addr_cl.sin_port=htons(8086);
    inet_pton(AF_INET,"172.18.0.1",&addr_cl.sin_addr);
   
    int check_conect=connect(client_fd,(struct sockaddr*)&addr_cl,sizeof(addr_cl));
    if(check_conect<0){
        perror("connect loi");
        exit(0);
    }
    char send1[1000],recv1[1000];
    while(1){
        printf("Nhap yeu cau cho server:\n");
        fgets(send1,sizeof(send1),stdin);
        int bytes_sent=send(client_fd,send1,1000,0);
        if(bytes_sent<0){
            perror("loi send");
            exit(0);
        }
        int byte_recv=recv(client_fd,recv1,sizeof(recv1),0);
        if(byte_recv<0){
            perror("recv loi");
            exit(0);
        }
        recv1[byte_recv]='\0';
        printf("%s",recv1);

    }
    close(client_fd);
}