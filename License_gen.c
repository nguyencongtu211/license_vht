
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<time.h>

#define KEY 0xAA

void encrypt(char *data){
    for(int i=0;data[i]!='\0';i++){
        data[i]^=KEY;
    }
}
int main(){
    FILE *fp;
    char device_mac[30];
    int choice;
    int days=0;
    char features[50];
    char license_data[1000];
    time_t now=time(NULL);
    struct tm *t=localtime(&now);
    char date[20];
    strftime(date,sizeof(date),"%d%m%Y",t);
    char filename[150];

    printf("==========Process A (Generator)==========\n");
    printf("Enter device MAC address: ");
    scanf("%s",device_mac);
    printf("Choice license type:\n");
    printf("1.license permanent\n");
    printf("2.license features & days\n");
    printf("choice: ");
    scanf("%d",&choice);
    getchar(); 
    printf("Enter features (comma separated): ");
    fgets(features,50,stdin);
    features[strcspn(features,"\n")]='\0';
    
    if(choice==1){
        days=-1;
        sprintf(filename,"license_%s_%s.txt",date,features);
        sprintf(license_data,"Device MAC:%s\nLicense Type:Permanent\nFeatures:%s\nExpire Days:%d\n",device_mac,features,days);
        FILE *fp=fopen(filename,"w");
        if(fp==NULL){
            printf("Error opening file!\n");
            return 1;
        }
        // fprintf(fp,"%s",license_data);
        encrypt(license_data);
        fwrite(license_data,1,strlen(license_data),fp);
        fclose(fp);
    }
    else if (choice == 2){
        printf("Enter expire days: ");
        scanf("%d",&days);
        sprintf(filename,"license_%s_%s_%ddays.txt",date,features,days);
        sprintf(license_data,"Device MAC:%s\nLicense Type:Time-limited\nFeatures:%s\nExpire Days:%d\n",device_mac,features,days);
        FILE *fp=fopen(filename,"w");
        if(fp==NULL){
            printf("Error opening file!\n");
            return 1;
        }
        // fprintf(fp,"%s",license_data);
        encrypt(license_data);
        fwrite(license_data,1,strlen(license_data),fp);
        fclose(fp);
    }
    

   return 0;
}
    

  

