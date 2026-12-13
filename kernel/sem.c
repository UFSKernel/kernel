#include <sem.h>
#include <stringutils.h>
#include <scheduler.h>

#ifndef NULL
#define NULL ((void*)0)
#endif

// Criacao de NUM_SEMAPHORES (10) semaforos estaticos
sem_t sems[NUM_SEMAPHORES] = {0};



sem_t* sys_sem_open(char name[], int flag, int value){
    if(strlen(name)>=MAX_SEM_NAME_SIZE) return NULL;

    int empty_space = -1;

    // Busca se ja existe um semaforo com esse nome e esta sendo usado
    for(int i = 0; i < NUM_SEMAPHORES; i++){
        if(!strcmp(name, sems[i].name) && sems[i].used == 1){
            
            // Se ja existir e a ideia era criar ele agora, retorna erro
            if(flag & SEM_CREATE) return NULL;
            
            // Se ja existe e a ideia era pegar acesso, retorna o semaforo
            return &sems[i];
        }
        // Aproveita a iteracao para encontrar um espaco livre
        if(!sems[i].used) empty_space = i;
    }
    
    // Se tem espaco e queremos criar
    if(empty_space != -1 && (flag & SEM_CREATE)){
        sems[empty_space].used = 1;
        strcpy(sems[empty_space].name, name);
        sems[empty_space].counter = value;

        return &sems[empty_space];
    }
    
    return NULL;
}

int sys_sem_post(sem_t* sem){
    if(sem == NULL || sem->used == 0) return -1;

    // Se nao tem ninguem esperando para acordar incrementamos o contador
    if(sem->head == sem->tail) sem->counter++;
    else{
        // Acorda o primeiro da fila
        sem->waiting_queue[sem->head]->state = READY;
        sem->head = (sem->head+1)%MAX_QUEUE_SIZE;
    }

    return 0;
}

int sys_sem_wait(sem_t* sem){
    if(sem == NULL || sem->used == 0) return -1;

    // Verifica se temos uma oportunidade disponivel
    if(sem->counter > 0){
        sem->counter--;
    }else{
        // Se nao existe oportunidades disponiveis o processo aguarda em uma fila
        if((sem->tail + 1)%MAX_QUEUE_SIZE == sem->head) return -1;
        sem->waiting_queue[sem->tail] = current;
        sem->tail = (sem->tail + 1)%MAX_QUEUE_SIZE;
        current->state = BLOCKED;
        pcb_elect();
    }

    return 0;
}


int sys_sem_destroy(sem_t* sem){
    if(sem == NULL || sem->used == 0) return -1;
    // Libera a struct estatica colocando used = 0 e reiniciando a fila
    sem->used = 0;
    sem->head = 0;
    sem->tail = 0;
    return 0;
}