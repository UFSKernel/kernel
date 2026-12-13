.text

// precaução caso seja apagado no interrupts.S
/*svc_handler:
    STMFD sp!, {r0-r12, lr}// salva o estado de usuario
    bl syscall_Handler      //chama o handler
    LDMFD sp!, {r0-r12, pc}^// retorna para o estado de usuario
                            // após executar a chamada   
*/

//Tabela de chamadas de sistema, aqui é onde efetivamente é executada a chamada,
//para criar uma nova adiciona a função e a coloque na tabela
//lembre-se de manter a ordem igual na tabela e no arquivo ponte entre
//modo usuário e supervisor, syscall.S
.global Syscall_Table
Syscall_Table:
    .word abort_handler
    .word fork_handler
    .word exec_handler
    .word exit_handler
    .word read_handler
    .word write_handler
    .word waitpid_handler
    .word sleep_handler
    .word sem_open_handler
    .word sem_post_handler
    .word sem_wait_handler
    .word sem_destroy_handler
    .word shm_create_handler
    .word shm_map_handler
    .word shm_unmap_handler
    .word shm_destroy_handler
    .word msgget_handler
    .word msgsnd_handler
    .word msgrcv_handler
    .word msgclose_handler
    .word socket_handler
    .word recv_handler
    .word send_handler


abort_handler:
    mov r0, #0x84000000          //Codigo base da especificação PSCI
    orr r0, r0, #0x00000008      //System Off command ID (0x84000008)
    hvc #0                       //hypervisor call, pois estamos usando uma cpu virtual

fork_handler:
    push {lr}
    bl sys_fork
    pop {pc}

exec_handler:
    push {lr}
    bl sys_exec
    pop {pc}

exit_handler:
    push {lr}
    bl sys_exit
    pop {pc}

read_handler:
    push {lr}
    bl sys_read
    pop {pc}

write_handler:
    push {lr}
    bl sys_write
    pop {pc}

waitpid_handler:
    push {lr}
    bl sys_waitpid
    pop {pc}

sleep_handler:
    push {lr}
    bl sys_sleep
    pop {pc}   

sem_open_handler:
    push {lr}
    bl sys_sem_open
    pop {pc}
   
sem_post_handler:
    push {lr}
    bl sys_sem_post
    pop {pc}

sem_wait_handler:
    push {lr}
    bl sys_sem_wait
    pop {pc}

sem_destroy_handler:
    push {lr}
    bl sys_sem_destroy
    pop {pc}

shm_create_handler:
    push {lr}
    bl sys_shm_create
    pop {pc}

shm_map_handler:
    push {lr}
    bl sys_shm_map
    pop {pc}

shm_unmap_handler:
    push {lr}
    bl sys_shm_unmap
    pop {pc}

shm_destroy_handler:
    push {lr}
    bl sys_shm_destroy
    pop {pc}
    
msgget_handler:
    push {lr}
    bl sys_msgget
    pop {pc}

msgsnd_handler:
    push {lr}
    bl sys_msgsnd
    pop {pc}

msgrcv_handler:
    push {lr}
    bl sys_msgrcv
    pop {pc}

msgclose_handler:
    push {lr}
    bl sys_msgclose
    pop {pc}
socket_handler:
    push {lr}
    bl sys_socket
    pop {pc}

recv_handler:
    push {lr}
    bl sys_recv
    pop {pc}

send_handler:
    push {lr}
    bl sys_send
    pop {pc}


.global syscall_Handler
.type syscall_Handler, %function
.extern serial_puts

.align 2
syscall_Handler:
    cmp r7, #23                     @ 23 é a quantidade de syscalls (0 a 22)
    bhs syscall_end                @ Branch se Higher or Same para o fim

    @ usa r12 e nao r3: r0-r3 carregam os argumentos (msgsnd/msgrcv usam 4)
    ldr r12, =Syscall_Table        @ carrega a tabela
    ldr r12, [r12, r7, LSL #2]     @ calcula o endereço lendo o R7 (R7 * 4)
    bx r12                         @ pula para o handler

syscall_end:
    bx lr
