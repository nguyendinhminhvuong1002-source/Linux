#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_READERS 5
#define NUM_WRITERS 2

int data = 0;

pthread_rwlock_t rwlock;


void *reader(void *arg) {
    int id = *(int *)arg;

    pthread_rwlock_rdlock(&rwlock);

    printf("Reader %d đọc data = %d\n", id, data);
    sleep(1); 

    pthread_rwlock_unlock(&rwlock);

    pthread_exit(NULL);
}

void *writer(void *arg) {
    int id = *(int *)arg;

    pthread_rwlock_wrlock(&rwlock);

    data++;
    printf("Writer %d ghi data = %d\n", id, data);
    sleep(2); // giả lập ghi lâu

    pthread_rwlock_unlock(&rwlock);

    pthread_exit(NULL);
}


int main() {
    pthread_t readers[NUM_READERS];
    pthread_t writers[NUM_WRITERS];

    int r_id[NUM_READERS];
    int w_id[NUM_WRITERS];

 
    pthread_rwlock_init(&rwlock, NULL);

    for (int i = 0; i < NUM_WRITERS; i++) {
        w_id[i] = i + 1;
        pthread_create(&writers[i], NULL, writer, &w_id[i]);
    }

    for (int i = 0; i < NUM_READERS; i++) {
        r_id[i] = i + 1;
        pthread_create(&readers[i], NULL, reader, &r_id[i]);
    }

    for (int i = 0; i < NUM_WRITERS; i++) {
        pthread_join(writers[i], NULL);
    }


    for (int i = 0; i < NUM_READERS; i++) {
        pthread_join(readers[i], NULL);
    }

    printf("\nFinal data = %d\n", data);

    pthread_rwlock_destroy(&rwlock);

    return 0;
}