#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

int count =0;
void sig_handler(int args)
{
    count++;
    printf("Time :%d second\n",count);
    if(count >= 10)
    {
        printf("done\n");
        exit(EXIT_SUCCESS);
    }
    alarm(1);
}


int main()
{
    if(signal(SIGALRM,sig_handler) == SIG_ERR)
    {
        fprintf(stderr,"Cant access \n");
        exit(EXIT_FAILURE);
    }
    
    alarm(1);

    while(1)
    {
        pause();
    }
    // printf("cac \n");
}