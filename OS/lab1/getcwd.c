#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(){
    char cwd[1024];
    char path[1024];

    if(getcwd(cwd, sizeof(cwd)) != NULL){
        printf("Current working directory: %s\n", cwd);
    } else {
        perror("getcwd() error");
    }

    printf("Enter the path to change directory: ");
    scanf("%s", path);
    if(chdir(path) == 0){
        if(getcwd(path,sizeof(path)) != NULL){
            printf("Current working directory: %s\n", path);
        }    
        else{
            perror("getcwd() error");
        }
    }
    else{
        perror("chdir");
    }
    return 0;
}