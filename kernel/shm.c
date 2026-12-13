#include <shm.h>
#include <stringutils.h>
#include <pmm.h>

#ifndef NULL
#define NULL ((void*)0)
#endif

// Definicao estatica
struct shm_object shm_objects[MAX_SHM_OBJECTS] = {0};
struct shm_mapping shm_mappings[MAX_SHM_MAPPING] = {0};

int sys_shm_create(char* name, int flag, unsigned int size){

    int empty_space = -1;

    // Busca se ja existe um objeto com esse nome e esta sendo usado
    for(int i = 0; i < MAX_SHM_OBJECTS; i++){
        if(!strcmp(name, shm_objects[i].name) && shm_objects[i].used == 1){
            // Se ja existir e a ideia era criar ele agora, retorna erro
            if(flag & SHM_CREATE) return -1;
            // Se ja existe e a ideia era verificar, retorna que encontrou
            return 0;
        }
        // Aproveita a iteracao para encontrar um espaco livre
        if(!shm_objects[i].used) empty_space = i;
    }

    // Se tem espaco e queremos criar
    if(empty_space != -1 && (flag & SHM_CREATE)){
        shm_objects[empty_space].used = 1;
        strcpy(shm_objects[empty_space].name, name);
        
        shm_objects[empty_space].size = size;
        shm_objects[empty_space].num_pages = (size + (PAGE_SIZE - 1)) / PAGE_SIZE;

        // Improviso a seguir!!! Essa iteracao aloca as paginas compartilhadas, isso nao acontece em uma memoria compartilhada real
        for(unsigned int i = 0; i < shm_objects[empty_space].num_pages && i < MAX_SHM_PAGES; i++){
            shm_objects[empty_space].pages[i].place_holder_page_pointer = pmm_alloc_block();
        }
        return 0;
    }
    return -1;
}

/* 
 * Funcao ainda nao implementada,
 * a ideia desta funcao e, cada processo que queria acessar a zona de memoria compartilhada
 * deve reservar paginas proprias com base no tamanho da zona e o tamanho da parte de interesse do processo 
*/
void* sys_shm_map(char* name, unsigned int object_offset, unsigned int size){
    (void) object_offset; (void) size;

    for(int i = 0; i < MAX_SHM_OBJECTS; i++){
        if(!strcmp(name, shm_objects[i].name) && shm_objects[i].used){
            return shm_objects[i].pages[0].place_holder_page_pointer;
        }
    }
    return NULL;
}

/* 
 * Funcao ainda não implementada, 
 * a ideia desta função é desconectar um processo da zona de memoria compartilha 
 * por meio da liberação das paginas do processo associadas a zona
 */
int sys_shm_unmap(char* name){
    (void)name;
    return -1;
}

int sys_shm_destroy(char* name){
    // Busca se existe um objeto com esse nome, e esta sendo usado
    for(int i = 0; i < MAX_SHM_OBJECTS; i++){
        if(!strcmp(name, shm_objects[i].name) && shm_objects[i].used == 1){
            // Marca como nao usado
            shm_objects[i].used = 0;
            return 0;
        }
    } 
    return -1;
}