#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>



void handler()
{
    int count = 5;
    while(count--)
    {
        
        printf("Received signal from parent\n");
        sleep(2);
    }
    exit(EXIT_SUCCESS);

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
        wait(&pid);
    }
    return 0;
}