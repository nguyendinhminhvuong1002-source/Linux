#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>




void sig_handler(int args)
{   
    // int id = *(int*)args;
    printf("\n keep going mtf\n");
    exit(EXIT_SUCCESS);
}

int main()
{
    sigset_t newset;
    
    if(signal(SIGINT,sig_handler) == SIG_ERR)
    {
        fprintf(stderr,"cant handle SIGINT\n");
        exit(EXIT_FAILURE);
    }
    // sleep(2);
    // kill(getpid(), SIGINT);
    sigemptyset(&newset);
    sigaddset(&newset,SIGINT);
    sigprocmask(SIG_SETMASK,&newset,NULL);
    printf("hello signal: %d  \n",getpid());
    while(1);
}
