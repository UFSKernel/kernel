#ifndef SEM_H
#define SEM_H

#define MAX_SEM_NAME_SIZE 32
#define MAX_QUEUE_SIZE 5
#define NUM_SEMAPHORES 10
#define SEM_CREATE 4

#include "process.h"

typedef struct{
    char used;
    char name[MAX_SEM_NAME_SIZE];
    unsigned counter;
    process waiting_queue[MAX_QUEUE_SIZE];
    int head;
    int tail;
} sem_t;

sem_t* sem_open(char name[], int flag, int value);

int sem_post(sem_t* sem);

int sem_wait(sem_t* sem);

int sem_destroy(sem_t* sem);

#endif //SEM_H