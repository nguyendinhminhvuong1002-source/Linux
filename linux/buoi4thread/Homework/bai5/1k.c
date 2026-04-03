#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h> 

#define MAX 1000000
#define SIZE 4

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

long long count = 0;

void *thread_handler(void *args)
{
    int id = *(int *)args;
    int chunk = MAX/SIZE;

    int start = (chunk*id) ;
    int end = (chunk *(id+1));
    
    long long sum = 0;
    long long check = 0;
    for(int i  = start ;i < end; i++)
    {
        sum += i;
        // check = sum;
    } 
    check = sum;
    sum = 0;
    printf("array %d: %d->%d  sum of array %lld\n", id,start,end,check);
    
    pthread_mutex_lock(&mutex);
    count += check;
    pthread_mutex_unlock(&mutex);

    // printf("array %d sum of array %lld\n", id,sum);
}

int main()
{
    pthread_t thread[SIZE]; 
    int id[SIZE];

    for(int i = 0 ;i < SIZE; i++)
    {
        id[i] = i;
        pthread_create(&thread[i],NULL,thread_handler,&id[i]);
    }

    for(int i =0 ; i < SIZE; i++)
    {
        pthread_join(thread[i], NULL);
    }
    printf("Sum of global data %lld\n", count);

    pthread_mutex_destroy(&mutex);
    return 0;
}