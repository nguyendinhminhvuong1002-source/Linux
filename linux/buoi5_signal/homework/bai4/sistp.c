#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <stdlib.h>


void sig_handler (int args)
{
    printf("SIGTSTP ignored\n");
}

int main()
{
    if(signal((SIGTSTP),sig_handler) == SIG_ERR)
    {
        fprintf(stderr,"cant execute signal \n");
        exit(EXIT_FAILURE);
    }

    printf("processing pid %d\n", getpid());
    while(1);
}