#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

int main() {
    char str[200];
    int fd1, fd2;
    mkfifo("fifo1", 0666);
    mkfifo("fifo2", 0666);

    while (1) {
        fd1 = open("fifo1", O_RDONLY);
        read(fd1, str, sizeof(str));
        close(fd1);

        int chars=0, words=0, lines=0;
        for (int i=0; str[i]!='\0'; i++) {
            chars++;
            if (str[i]==' ') words++;
            if (str[i]=='\n') lines++;
        }
        words++; lines++;

        char result[200];
        sprintf(result,"Chars=%d Words=%d Lines=%d\n",chars,words,lines);

        fd2 = open("fifo2", O_WRONLY);
        write(fd2, result, strlen(result)+1);
        close(fd2);
    }
    return 0;
}
