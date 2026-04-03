#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

int count_even =0;
int count_odd = 0;


void *handler_even(void *args)
{
    for(int i = 0 ;i <= 100 ; i++)
    {
        if(i %2 == 0)
        {
            printf("even number: %d\n", i);
            count_even++;
        }
    }
}

void *handler_odd(void *args)
{

    for(int i = 0 ;i <= 100 ; i++)
    {
        if(i %2 != 0)
        {
            printf("odd number: %d\n", i);
            count_odd++;
        }
    }

}

int main()
{
    pthread_t thread1, thread2;
    
    pthread_create(&thread1,NULL,handler_even,NULL);
    pthread_create(&thread2,NULL,handler_odd,NULL);
    pthread_join(thread1,NULL);
    pthread_join(thread2,NULL);

    printf("sum of odd number : %d", count_odd);
    printf("sum of even number : %d", count_even);
    return 0;
}