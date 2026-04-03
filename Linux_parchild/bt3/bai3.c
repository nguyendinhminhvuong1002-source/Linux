#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>

void handler()
{
    printf("processing childprocess\n");
}

int main ()
{ 
    pid_t pid; 
    pid = fork(); 

    if(0 == pid )
    { 
        printf("childprocess PID: %d\n wait for prarent push: \n",getpid()); 
        signal(SIGUSR1,handler);
        while(1)
        {
            pause();
        }
    }
    else 
    {
        sleep(2);
        printf("parent PID: %d \n parent processing\n", getpid());
        kill(pid, SIGUSR1);
    }
    return 0;
}