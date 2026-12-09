#ifndef SHM_H
#define SHM_H

#define MAX_SHM_NAME_SIZE 32
#define MAX_SHM_PAGES 4
#define MAX_SHM_OBJECTS 4
#define MAX_SHM_MAPPING 16
#define SHM_CREATE 4

enum shm_page_state{
    SHM_PAGE_UNALLOCATED,
    SHM_PAGE_RESIDENT,
    SHM_PAGE_SWAPPED
};

struct shm_page{
    enum shm_page_state state;

    unsigned int frame;         // Frame fisico, se estiver na RAM
    unsigned int swap_slot;     // Posicao swap, se estiver no disco

    void* place_holder_page_pointer; // Isso nao faz parte da implementacao final, eh apenas uma adaptacao para que o codigo funcione e a ideia de memoria compartilhada possa ser observada funcinando
};

struct shm_object{
    char used;          // Para lidar com a falta de malloc

    char name[MAX_SHM_NAME_SIZE];

    unsigned int size;
    unsigned int num_pages;

    struct shm_page pages[MAX_SHM_PAGES];
    
};

struct shm_mapping{
    struct shm_object* object;
    
    char* virtual_start;

    unsigned int mapping_size;
    unsigned int object_offset;
};

int shm_create(char* name, int flag, unsigned int size);

void* shm_map(char* name, unsigned int object_offset, unsigned int size);

int shm_unmap(char* name);

int shm_destroy(char* name);


#endif //SHM_H