#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

pthread_t thread1, thread2;

typedef struct data
{
    char a[10];
    int b;
}data;


void *thread_handeler1(void *args)
{   
    pthread_t id =  pthread_self();
    if(pthread_equal(id,thread1))
    {
        printf("thread 1 is on process\n");
    }
    else
    {
        printf("thread 2 is on process\n");
    }
    
    // printf("thread %d, is processing\n",id);
    
}


int main(int agrc, char* argv[])
{
    // int id1 = 1;
    // int id2 = 2;

    pthread_create(&thread1, NULL, &thread_handeler1,NULL);
    sleep(2);
    pthread_create(&thread2, NULL, &thread_handeler1,NULL);
    sleep(2);   
    pthread_join(thread1,NULL);
    
    pthread_join(thread2,NULL);

    printf("this is main thread\n");
    return 0;
}