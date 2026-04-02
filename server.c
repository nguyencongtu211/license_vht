#include<stdio.h>
#include<time.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<stdlib.h>
#include<unistd.h>
int main(){
    int server_fd,client_fd;
    socklen_t client_len;
    

    server_fd=socket(AF_INET,SOCK_STREAM,0);
    if(server_fd<0){
        perror("socket ko tao duoc");
        exit(0);
    }
    struct sockaddr_in addr_sv;
    addr_sv.sin_family=AF_INET;
    addr_sv.sin_port=htons(8086);
    addr_sv.sin_addr.s_addr=INADDR_ANY;
    int bind_check=bind(server_fd,(struct sockaddr *)&addr_sv,sizeof(addr_sv));
    if(bind_check<0){
        perror("bind server k thanh cong");
        exit(0);
    }
    int listen_check=listen(server_fd,10);
    if(listen_check<0){
        perror("listen loi");
        exit(0);
    }
    client_len=sizeof(addr_sv);
    client_fd=accept(server_fd,(struct sockaddr*)&addr_sv,&client_len);
    if(client_fd<0){
        perror("accept loi");
        exit(0);
    }
    char buffer_sv[1000],send_sv[1000];
    while(1){
        int bytes_recv=recv(client_fd,buffer_sv,1000,0);
        if(bytes_recv<0){
            perror("recv loi");
            exit(0);
        }
        buffer_sv[bytes_recv]='\0';
        printf("%s\n",buffer_sv);
        printf("gui yeu cau cho client: \n");
        fgets(send_sv,sizeof(send_sv),stdin);
        int byte_send=send(client_fd,send_sv,sizeof(send_sv),0);
        if(byte_send<0){
            perror("send cho client loi");
            exit(0);
        }

    }
    close(server_fd);
    close(client_fd);
}