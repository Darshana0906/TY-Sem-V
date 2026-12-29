#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int
main(int argc, char *argv[])
{
    int fd1, fd2, n;
    char buf[512];

    if(argc != 3){
        printf("missing source file\n");
        exit(1);
    }

    fd1 = open(argv[1], O_RDONLY);
    if(fd1 < 0){
        printf("can't open");
        exit(1);
    }

    fd2 = open(argv[2], O_WRONLY | O_CREATE | O_TRUNC);
    if(fd2 < 0){
        printf("missing dest file or can't create");
        close(fd1);
        exit(1);
    }

    while((n = read(fd1, buf, sizeof(buf))) > 0){
        write(fd2, buf, n);
    }

    close(fd1);
    close(fd2);

    exit(0);
}
