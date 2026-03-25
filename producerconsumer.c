#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define SIZE 5 // Size of buffer

int buffer[SIZE];         // Shared buffer
int in = 0, out = 0;      // Producer and Consumer index

sem_t empty, full;        // Semaphore to track empty/full slots
pthread_mutex_t mutex;    // Mutex for critical section

// Producer function
void* producer(void* arg) {
    int item = 1;
    while (1) {
        sem_wait(&empty);                      // Wait if buffer is full
        pthread_mutex_lock(&mutex);            // Enter critical section

        buffer[in] = item;                     // Add item to buffer
        printf("Producer produced: %d\n", item);
        in = (in + 1) % SIZE;
        item++;

        pthread_mutex_unlock(&mutex);          // Exit critical section
        sem_post(&full);                       // Signal the buffer has a new item

        sleep(1);                              // Simulate delay
    }
    return NULL;
}

// Consumer function
void* consumer(void* arg) {
    int item;
    while (1) {
        sem_wait(&full);                       // Wait if buffer is empty
        pthread_mutex_lock(&mutex);            // Enter critical section

        item = buffer[out];                    // Consume item from buffer
        printf("Consumer consumed: %d\n", item);
        out = (out + 1) % SIZE;

        pthread_mutex_unlock(&mutex);          // Exit critical section
        sem_post(&empty);                      // Signal a new empty slot

        sleep(2);                              // Simulate delay
    }
    return NULL;
}

// Main function
int main() {
    pthread_t prod, cons;

    // Initialize semaphores and mutex
    sem_init(&empty, 0, SIZE);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create producer and consumer threads
    pthread_create(&prod, NULL, producer, NULL);
    pthread_create(&cons, NULL, consumer, NULL);

    // Wait for threads to finish (infinite loop in this case)
    pthread_join(prod, NULL);
    pthread_join(cons, NULL);

    // Destroy semaphores and mutex (not reached in this example)
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}

