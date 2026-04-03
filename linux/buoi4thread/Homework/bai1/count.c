#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

int count = 0; 

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *thread_handler(void *args)
{   
    // pthread_mutex_lock(&mutex); 
    while(1)
    {
        pthread_mutex_lock(&mutex);
        if(count >= 10000)
        {
            pthread_mutex_unlock(&mutex);
            break;
        }
        printf("increse count var: %d\n",count++);
        pthread_mutex_unlock(&mutex);
    }
    // pthread_mutex_unlock(&mutex);
}

int main()
{ 
    printf("Running new version");
    pthread_t thread1, thread2, thread3;

    pthread_create(&thread1,NULL,thread_handler,NULL);
    pthread_create(&thread2,NULL,thread_handler,NULL);
    pthread_create(&thread3,NULL,thread_handler,NULL);

    pthread_join(thread1,NULL);
    pthread_join(thread2,NULL);
    pthread_join(thread3,NULL);

    printf("count = %d ",count);

}