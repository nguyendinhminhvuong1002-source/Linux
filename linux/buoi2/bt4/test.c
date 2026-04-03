#include <sys/stat.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>

int main()
{
    char *filename = "hi.txt";
    int fd = open(filename, O_RDWR | O_CREAT, 0664);
    write(fd,"hello\n" ,6);
    close(fd);
    struct stat filestat;
    stat(filename,&filestat);
    printf("file name: %s\n", filename);
    
    if(S_ISREG(filestat.st_mode))
    {
        printf("file type: regular file \n");
    }
    printf("file size:%ld byte \n", filestat.st_size);
    printf("last modifile: %s \n",ctime(&filestat.st_ctime));
}
