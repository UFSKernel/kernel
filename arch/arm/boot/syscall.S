// adicionar aqui codigo da chamada de sistema, 
//a ordem deve ser igual a da tabela
.equ ABORT_CALL, 0
.equ SYS_FORK, 1
.equ SYS_EXEC, 2
.equ SYS_EXIT, 3
.equ SYS_READ, 4
.equ SYS_WRITE, 5
.equ SYS_WAITPID, 6
.equ SYS_SLEEP, 7
.equ SYS_SEM_OPEN, 8
.equ SYS_SEM_POST, 9
.equ SYS_SEM_WAIT, 10
.equ SYS_SEM_DESTROY, 11
.equ SYS_SHM_CREATE, 12
.equ SYS_SHM_MAP, 13
.equ SYS_SHM_UNMAP, 14
.equ SYS_SHM_DESTROY, 15
.equ SYS_MSGGET, 16
.equ SYS_MSGSND, 17
.equ SYS_MSGRCV, 18
.equ SYS_MSGCLOSE, 19
.equ SYS_SOCKET, 20
.equ SYS_RECV, 21
.equ SYS_SEND, 22
.text


.global abort
.type abort, %function
abort:
    push {r7, lr}
    mov r7, #ABORT_CALL
    SVC #0
    pop {r7, pc} 


.global fork
.type fork, %function
fork:
    push {r7, lr}
    mov r7, #SYS_FORK
    SVC #0
    pop {r7, pc} 


.global exec
.type exec, %function
exec:
    push {r7, lr}
    mov r7, #SYS_EXEC
    SVC #0
    pop {r7, pc} 


.global exit
.type exit, %function
exit:
    push {r7, lr}
    mov r7, #SYS_EXIT
    SVC #0
    pop {r7, pc}


.global read
.type read, %function
read:
    push {r7, lr}
    mov r7, #SYS_READ
    SVC #0
    pop {r7, pc}


.global write
.type write, %function
write:
    push {r7, lr}
    mov r7, #SYS_WRITE
    SVC #0
    pop {r7, pc}


.global waitpid
.type waitpid, %function
waitpid:
    push {r7, lr}
    mov r7, #SYS_WAITPID
    SVC #0
    pop {r7, pc}

.global sleep
.type sleep, %function
sleep:
    push {r7, lr}
    mov r7, #SYS_SLEEP
    SVC #0
    pop {r7, pc}

.global sem_open
.type sem_open, %function
sem_open:
    push {r7, lr}
    mov r7, #SYS_SEM_OPEN
    SVC #0
    pop {r7, pc}

.global sem_post
.type sem_post, %function
sem_post:
    push {r7, lr}
    mov r7, #SYS_SEM_POST
    SVC #0
    pop {r7, pc}

.global sem_wait
.type sem_wait, %function
sem_wait:
    push {r7, lr}
    mov r7, #SYS_SEM_WAIT
    SVC #0
    pop {r7, pc}

.global sem_destroy
.type sem_destroy, %function
sem_destroy:
    push {r7, lr}
    mov r7, #SYS_SEM_DESTROY
    SVC #0
    pop {r7, pc}

.global shm_create
.type shm_create, %function
shm_create:
    push {r7, lr}
    mov r7, #SYS_SHM_CREATE
    SVC #0
    pop {r7, pc}

.global shm_map
.type shm_map, %function
shm_map:
    push {r7, lr}
    mov r7, #SYS_SHM_MAP
    SVC #0
    pop {r7, pc}

.global shm_unmap
.type shm_unmap, %function
shm_unmap:
    push {r7, lr}
    mov r7, #SYS_SHM_UNMAP
    SVC #0
    pop {r7, pc}

.global shm_destroy
.type shm_destroy, %function
shm_destroy:
    push {r7, lr}
    mov r7, #SYS_SHM_DESTROY
    SVC #0
    pop {r7, pc}



// chamadas de mensagens (IPC)
.global msgget
.type msgget, %function
msgget:
    push {r7, lr}
    mov r7, #SYS_MSGGET
    SVC #0
    pop {r7, pc}


.global msgsnd
.type msgsnd, %function
msgsnd:
    push {r7, lr}
    mov r7, #SYS_MSGSND
    SVC #0
    pop {r7, pc}


.global msgrcv
.type msgrcv, %function
msgrcv:
    push {r7, lr}
    mov r7, #SYS_MSGRCV
    SVC #0
    pop {r7, pc}


.global msgclose
.type msgclose, %function
msgclose:
    push {r7, lr}
    mov r7, #SYS_MSGCLOSE
.global socket
.type socket, %function
socket:
    push {r7, lr}
    mov r7, #SYS_SOCKET
    SVC #0
    pop {r7, pc} 

.global recv
.type recv, %function
recv:
    push {r7, lr}
    mov r7, #SYS_RECV
    SVC #0
    pop {r7, pc}

.global send
.type send, %function
send:
    push {r7, lr}
    mov r7, #SYS_SEND
    SVC #0
    pop {r7, pc}

/*

exemplo:
    push {r7, lr} guardar o endereço da chamada

    swap de registradores para organizar parametros

    mov r0, #CHAMADA //r0 é definido como registrador com o codigo da chamada,
                     //e o resto do sistema so funciona seguindo esse padrão

    SVC #0 // É a instrução trap, 
           // necessária para ir ao modo supervisor e executar qualquer chamada

    pop {r7, pc} retorna para quem chamou
    
 */



    


    
