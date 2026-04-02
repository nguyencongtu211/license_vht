#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<time.h>
#include<sys/socket.h>
#include<sys/un.h>
#include<sys/types.h>
#include<wait.h>
#define SOCKET_PATH "/tmp/license_socket"
#define MAX 1024


int main(){
    int sock;
    struct sockaddr_un addr;
    char cmd[MAX],res[MAX];
    printf("License CLI (process C)\n");
    printf("Cac mau lenh:\n");
    printf("1.feature A\n");
    printf("2.license get URL\n");
    printf("3.license active NAME\n");
    printf("4.license show\n");
     printf("4.license extend (feature) (extra)\n");

    printf("nhap exit de thoat\n\n");
    while(1){
        printf(">> ");
        fgets(cmd,sizeof(cmd),stdin);
        cmd[strcspn(cmd,"\n")]=0;
        if(strcmp(cmd,"exit")==0) break;
        sock=socket(AF_UNIX,SOCK_STREAM,0);
        if(sock<0){
            perror("khong tao duoc socket");
            exit(0);
        }
        addr.sun_family=AF_UNIX;
        strcpy(addr.sun_path,SOCKET_PATH);
        if(connect(sock,(struct sockaddr *)&addr,sizeof(addr))<0){
            perror("khong ket noi duoc process B");
            exit(0);
        }
        write(sock,cmd,strlen(cmd));
        memset(res,0,MAX);
        read(sock,res,MAX);

        printf("%s\n",res);
        
        close(sock);
    }
    return 0;
}
