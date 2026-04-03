#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER 10000

int file_to_write(const char *filename, const char *data)
{
    int fd = open(filename, O_CREAT | O_WRONLY, 0644);

    if(fd  < 0 )
    {
        printf("cant not create file \n");
        return -1;
    }
    ssize_t size = write(fd, data, strlen(data));

    if(size < strlen(data))
    {
        printf("Cant write data \n");
        return -1;
    }
    close(fd);
}

void file_to_read(const char *filename)
{
    int fd = open(filename, O_RDONLY,0444);
    ssize_t byte_read;
    if(fd < 0)
    {
        return;
    }
    char buf[BUFFER];
    byte_read = read(fd,buf, sizeof(buf));
    printf("%s",buf);
    close(fd);
} 

void seek_read(const char *filename, int position ,const char *data)
{
    int fd = open(filename, O_RDWR);

    char buf[BUFFER];
    if(fd < 0)
    {
        printf("cant open the fd\n");
        return ;
    }
    off_t seak =  lseek(fd, position, SEEK_SET);
    if(seak < 0)
    {
        printf("cant seek \n");
        return ;
    }

    ssize_t wr = write(fd,data, strlen(data));

    lseek(fd,0,SEEK_SET);
    ssize_t re = read(fd, buf, sizeof(buf));
    printf("%s",buf);


    close(fd);
}

int main()
{
    char *filename = "example.txt";
    file_to_write(filename, "yeu be bo \n");
    file_to_read(filename);
    seek_read(filename,5,"AAAAA");

}
