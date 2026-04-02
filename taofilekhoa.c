#include <stdio.h>

#define KEY 0xAA

int main(){
    char pass[] = "123456";
    for(int i=0; pass[i]; i++){
        pass[i] ^= KEY;
    }

    FILE *f = fopen("pass.enc","w");
    fwrite(pass, 1, 6, f);
    fclose(f);

    return 0;
}