#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/select.h>
#include <errno.h>
#include <string.h>
void handle_sigint(int sig)
{
    printf("\n[+] SIGINT received (Ctrl+C)\n");
}

void handle_sigterm(int sig)
{
    printf("\n[+] SIGTERM received. Exiting...\n");
    exit(0);
}

int main()
{

    signal(SIGINT, handle_sigint);
    signal(SIGTERM, handle_sigterm);

    fd_set readfds;

    while (1)
    {
        
        FD_ZERO(&readfds);

       
        FD_SET(STDIN_FILENO, &readfds);

        printf(">> Waiting for input: ");
        fflush(stdout);


        int ret = select(STDIN_FILENO + 1, &readfds, NULL, NULL, NULL);

        
        if (ret < 0)
        {
            if (errno == EINTR)
            {
               
                continue;
            }
            perror("select error");
            exit(1);
        }

      
        if (FD_ISSET(STDIN_FILENO, &readfds))
        {
            char buffer[100];

            if (fgets(buffer, sizeof(buffer), stdin) != NULL)
            {
                if(strncmp(buffer, "STGTERM", sizeof(buffer)))
                {
                    kill(getpid(), SIGTERM);
                }
                printf("[INPUT]: %s", buffer);
            }
        }
    }

    return 0;
}