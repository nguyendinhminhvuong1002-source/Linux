#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <stdint.h>

int count = 3;


void sig_handler(int args)
{
    
    if(count != 0)
    {
        count--;
        printf("\nSIGINT received \n");
    }
    if(count ==0)
    {
        exit(EXIT_SUCCESS);
    }
    
}


int main()
{
    if(signal(SIGINT,&sig_handler) == SIG_ERR)
    {
        fprintf(stderr,"Cant make sig \n");
        exit(EXIT_FAILURE);
    }
    printf("PID :%d \n",getpid());
    while(1);
    return 0;
}
