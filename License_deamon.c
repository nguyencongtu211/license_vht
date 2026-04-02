#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<time.h>
#include<sys/socket.h>
#include<sys/un.h>
#include<sys/types.h>
#include<wait.h>
#include <fcntl.h>
#include <sys/stat.h>

#define SOCKET_PATH "/tmp/license_socket"
#define MAX 1024
#define SAVE_FILE "/root/tu/.active.data"
#define KEY 0xAA

// ================= DAEMON =================
void daemonize(){
    pid_t pid = fork();

    if(pid < 0) exit(1);
    if(pid > 0) exit(0);

    if(setsid() < 0) exit(1);

    pid = fork();
    if(pid < 0) exit(1);
    if(pid > 0) exit(0);

    umask(0);
    chdir("/");

    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);

    open("/dev/null", O_RDONLY);
    open("/dev/null", O_RDWR);
    open("/dev/null", O_RDWR);
}

// ================= ENCRYPT =================
void encrypt(char *data){
    for(int i=0;data[i]!='\0';i++){
        data[i]^=KEY;
    }
}

// ================= READ PASSWORD =================
void read_password(char *pass){
    FILE *f = fopen("/root/tu/pass.enc","r");
    if(!f) exit(1);

    int len = fread(pass,1,100,f);
    fclose(f);

    encrypt(pass);
    pass[len] = '\0';
}

// ================= SCP =================
void run_scp(const char *url, char *res){
    pid_t pid = fork();

    if(pid == 0){
        char pass[100];
        read_password(pass);

        char remote[256];
        sprintf(remote, "intern@172.19.20.217:%s", url);

        execl("/usr/bin/sshpass","sshpass",
               "-p", pass,
               "scp",
               remote,
               "/root/tu",
               NULL);

        exit(1);
    }
    else{
        int status;
        waitpid(pid,&status,0);

        if(WIFEXITED(status) && WEXITSTATUS(status)==0){
            strcpy(res,"download success\n");
        }else{
            strcpy(res,"download failed\n");
        }
    }
}

// ================= TIME =================
int get_remaining_day(int total_days, time_t start){
    if (total_days == -1) return -1;
    time_t now=time(NULL);
    int used_days=(now-start)/86400;
    int remain_days=total_days-used_days;
    if(remain_days<0) remain_days=0;
    return remain_days;
}

int get_remaining_hour(int total_days, time_t start){
    if(total_days == -1) return -1;
    time_t now=time(NULL);
    int used_hour=(now-start)/86400;
    int remain_hour=total_days*24-used_hour;
    if(remain_hour<0) remain_hour=0;
    return remain_hour;
}

// ================= STRUCT =================
typedef struct{
    char features[50];
    int days;
} License;

typedef struct{
    char feature_ac[50];
    int total_days_ac;
    time_t start_time_ac;
} Activelist;

License licenses[10];
Activelist active_license[10];

int license_count=0;
int active_count=0;

// ================= SAVE =================
void save_active(){
    FILE *fp = fopen(SAVE_FILE,"w");
    if(!fp) return;
    char buffer[1000]="";
    for(int i=0;i<active_count;i++){
        char line[200];
        sprintf(line,"%s %d %ld\n",
            active_license[i].feature_ac,
            active_license[i].total_days_ac,
            active_license[i].start_time_ac);
            strcat(buffer,line);
    }
    encrypt(buffer);
    fwrite(buffer,1,strlen(buffer),fp);
    fclose(fp);
}

// ================= LOAD ACTIVE =================
void load_active(){
    FILE *fp = fopen(SAVE_FILE,"r");
    if(!fp) return;

    active_count=0;
    char buffer[1000]="";
    int n=fread(buffer,1,sizeof(buffer)-1,fp);
    buffer[n]='\0';
    fclose(fp);
    encrypt(buffer);

    active_count = 0;

    char *line = strtok(buffer,"\n");

   while(line && active_count < 10){
        sscanf(line,"%s %d %ld",
            active_license[active_count].feature_ac,
            &active_license[active_count].total_days_ac,
            &active_license[active_count].start_time_ac);

        active_count++;
        line = strtok(NULL,"\n");
    }
}
    

// ================= DELETE EXPIRED =================
void delete_expired(){
    for(int i=0;i<active_count;i++){
        int hour=get_remaining_hour(active_license[i].total_days_ac,active_license[i].start_time_ac);
        if(hour!=-1 && hour==0){
            for(int j=i;j<active_count-1;j++){
                active_license[j]=active_license[j+1];
            }
            active_count--;
            i--;
        }
    }
    save_active();
}

// ================= LOAD LICENSE =================
void load_license(const char *filename){
    license_count=0;

    char fullpath[200]="";
    sprintf(fullpath,"/root/tu/%s",filename);

    FILE *f=fopen(fullpath,"r");
    if(!f) return;

    char buffer[1000]="";
    int n=fread(buffer,1,sizeof(buffer)-1,f);
    buffer[n]='\0';
    fclose(f);

    encrypt(buffer);

    char *line=strtok(buffer,"\n");
    char feature[50];

    while(line){
        if(strncmp(line,"Features:",9)==0){
            sscanf(line,"Features:%s",feature);
        }
        else if(strncmp(line,"Expire Days:",12)==0){
            int days;
            sscanf(line,"Expire Days:%d",&days);

            strcpy(licenses[license_count].features,feature);
            licenses[license_count].days=days;
            license_count++;
        }
        else if(strncmp(line,"Type:PERMANENT",14)==0){
            strcpy(licenses[license_count].features,feature);
            licenses[license_count].days=-1;
            license_count++;
        }
        line=strtok(NULL,"\n");
    }
}

// ================= GET FILENAME =================
void get_filename(const char *path, char *name) {
    char *p = strrchr(path, '/');
    if (p!=NULL) strcpy(name, p + 1);
    else strcpy(name, path);
}

// ================= HANDLE =================
void handle(char *cmd, char *res){
    load_active();      // FIX
    delete_expired();

    // license get
    if(strncmp(cmd,"license get",11)==0){
        char URL[100];
        sscanf(cmd,"license get %s",URL);
        run_scp(URL,res);
    }

    // license active
    else if(strncmp(cmd,"license active",14)==0){
        char path[200], filename[100];
        int found=0;

        sscanf(cmd,"license active %s",path);
        get_filename(path,filename);

        load_license(filename);

        for(int i=0;i<active_count;i++){
            for(int j=0;j<license_count;j++){
                if(strcmp(active_license[i].feature_ac,licenses[j].features)==0){
                    found=1;
                    break;
                }
            }
        }

        if(found){
            strcpy(res,"license da duoc active roi");
        }else{
            for(int i=0;i<license_count;i++){
                strcpy(active_license[active_count].feature_ac,licenses[i].features);
                active_license[active_count].total_days_ac=licenses[i].days;
                active_license[active_count].start_time_ac=time(NULL);
                active_count++;
            }

            save_active();
            strcpy(res,"activate success");
        }
    }

    // show
    else if(strncmp(cmd,"license show",12)==0){
        char res_buffer[1000]="";
        for(int i=0;i<active_count;i++){
            int remain_days=get_remaining_day(active_license[i].total_days_ac,active_license[i].start_time_ac);

            char line[200];
            if(remain_days==-1){
                sprintf(line,"Features:%s, Permanent\n", active_license[i].feature_ac);
            }
            else{
                sprintf(line,"Features:%s, Days:%d\n",active_license[i].feature_ac,remain_days);
            }
            
            strcat(res_buffer,line);
        }
        strcpy(res,res_buffer);
    }
    //feature
    else if(strncmp(cmd,"feature",7)==0){ 
        char feature[100]=""; 
        int a,b; 
        int found1=0; 
        sscanf(cmd,"feature %s %d %d",feature,&a,&b); 
        load_active(); 
        for(int i=0;i<active_count;i++){ 
            if(strcmp(feature,active_license[i].feature_ac)==0){ 
                found1=1; 
                if(strcmp(feature,"cong")==0){ 
                    sprintf(res,"ket qua la: %d",a+b); 
                } 
                else if(strcmp(feature,"nhan")==0){ 
                    sprintf(res,"ket qua la: %d",a*b); 
                } break; 
            } 
        }
        if(!found1){ 
            strcpy(res,"feature inactive"); 
        }
}
}

// ================= MAIN =================
int main(){
    daemonize();

    int server_fd,client_fd;
    char cmd[MAX],res[MAX];
    struct sockaddr_un addr_sv;

    unlink(SOCKET_PATH);

    server_fd=socket(AF_UNIX,SOCK_STREAM,0);

    addr_sv.sun_family=AF_UNIX;
    strcpy(addr_sv.sun_path,SOCKET_PATH);

    bind(server_fd,(struct sockaddr *)&addr_sv,sizeof(addr_sv));
    listen(server_fd,10);

    while(1){
        struct sockaddr_un addr_cl;
        socklen_t len_cl = sizeof(addr_cl);

        client_fd = accept(server_fd,(struct sockaddr *)&addr_cl,&len_cl);

        memset(cmd,0,MAX);
        read(client_fd,cmd,MAX);

        memset(res,0,MAX);
        handle(cmd,res);

        write(client_fd,res,strlen(res));
        close(client_fd);
    }
}