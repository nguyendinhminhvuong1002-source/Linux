#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
int data = 0;
int ready = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *consummer(void *args)
{
    pthread_mutex_lock(&mutex); 
    while (0 == ready) // check right 
    {
        printf("Consummer is ready !\n"); 
        pthread_cond_wait(&cond,&mutex);
    }

    for(uint8_t i = 0; i <= 10; i++)
    {
        data = i; 
        printf("Consumer receipt data: %d\n", data);
    }

    pthread_mutex_unlock(&mutex);

}

void *producer(void *args)
{
    pthread_mutex_lock(&mutex);
    printf("data is on ready\n");
    ready = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
}

int main()
{
    pthread_t thread1, thread2; 

    pthread_create(&thread1, NULL, consummer, NULL); 
    sleep(3); 
    pthread_create(&thread2, NULL, producer,NULL); 

    pthread_join(thread1,NULL); 
    pthread_join(thread2,NULL);

    return 0;
}