#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define NUM_READ 5
#define NUM_WRITE 2

pthread_rwlock_t rwd = PTHREAD_RWLOCK_INITIALIZER ;

int g_data = 0;


void *Pthread_read( void *args)
{
    int id = *(int*)args;
    pthread_rwlock_rdlock(&rwd); 

    printf("pthread readata %d\n",g_data);

    sleep(2); 

    pthread_rwlock_unlock(&rwd); 
    pthread_rwlock_destroy(&rwd);
    return NULL;
}


void *Pthread_write( void *args)
{
    int id = *(int*) args;
    pthread_rwlock_wrlock(&rwd);

    printf("pthread write data %d\n",g_data++);

    sleep(2); 
    pthread_rwlock_unlock(&rwd); 
    pthread_rwlock_destroy(&rwd);
    return NULL;
}

int main(int argc, const char *argv)
{
    int ret; 
    pthread_t thread_read[NUM_READ];
    pthread_t thread_write[NUM_WRITE];

    /*CREATE READ THREAD*/
    
    for(int i = 0 ;i <= NUM_READ; i++)
    {
        // printf("Thread read: %d\n",i);
        pthread_create(&thread_read[i], NULL,Pthread_read, &i);
    }

    for(int i = 0 ;i < NUM_WRITE; i++)
    {
        // printf("Thread write: %d\n",i);
        pthread_create(&thread_write[i], NULL,Pthread_write, &i);
    }
    
    for(int i = 0 ;i <= NUM_READ; i++)
    {
        printf("Thread stop read: %d, data :%d\n",i,g_data);
        pthread_join(thread_read[i],NULL);
    }
    for(int i = 0 ;i < NUM_WRITE; i++)
    {
        printf("Thread stop write:%d, data :%d\n",i,g_data);
        pthread_join(thread_write[i],NULL);
    }


    printf("main thread \n");

    return 0;
}