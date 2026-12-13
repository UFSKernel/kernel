#include <programas.h>
#include <syscall.h>
#include <stringutils.h>
#include <stdio.h>
#include <sem.h>
#include <shm.h>
#include <messages.h>
#include <virtio.h>

program program_table[] = {
    {"programa1", "Imprime texto de teste várias vezes na tela.", programa1},
    {"programa2", "Imprime texto de teste algumas vezes na tela.", programa2},
    {"count", "Conta de 1 até o número passado como argumento.", prog_count},
    {"prime", "Imprime os n primeiros números primos.", prog_prime},
    {"multitask", "Exemplo de paralelismo.", prog_multitask},
    {"memcopy", "Copia conteúdo do argumento para uma variável.", prog_memcpy},
    {"exit", "Desliga o sistema.", prog_exit},
    {"help", "Imprime os comandos do sistema.", prog_help},
    {"evento", "Imprime o visual de evento do UFSKernel.", prog_evento},
    {"semaphores", "Mostra uma conversa entre um processo produtor e processos consumidores utilizando o mecanismo de IPC 'Semáforos'.", prog_sem},
    {"sharedmemory", "Mostra a interação de 2 processos por meio do mecanismo de IPC 'Shared Memory'.", prog_shm},
    {"prodcons", "Produtor-consumidor com fila de mensagens (opcional: n itens).", prog_prodcons},
    {"rede1", "teste de rede, use um numero de porta como argumento e envie algo para ela.", socket_listen},
    {"rede2", "teste de rede, envia uma mensagem padrão atravez da rede para o endereço local.", socket_send},
    {0, 0, 0}
};

void prog_init_idle(int argc, char** argv) {
    (void)argc; (void)argv;

    if (!fork()) exec(prog_shell, 0, 0); // Cria a shell

    // O processo original (PID 0) vira o idle process
    // Ele só vai rodar quando nenhum outro processo quiser a CPU.
    while(1) {
        // TODO: wait for interrupt, por enquanto CPU fica em 100% aqui
    }
}


void socket_listen(int argc, char** argv){
    (void)argv;
     
    if(argc>1){

    char m[65];
    

    volatile unsigned bytes_lidos = 0;
    int porta = atoi(argv[argc-1]);
    bytes_lidos = recv(porta, m, 40);

    if(bytes_lidos > 0){

            printf("Chegou algo.\n");

            m[bytes_lidos] = 0;
            puts(m);
            
    }
    else
        printf("Chegou nada.\n");
    }

    exit();
}

void socket_send(int argc, char** argv){
    (void)argc; (void)argv;

    char m[] = "Mensagem enviada do UFSKernel!";

    send(0, m, sizeof(m));

    exit();
}





void programa1(int argc, char** argv) {
    (void)argc; (void)argv;
    for(int i = 0; i < 10000; i++) {
        write("Processo rodando programa 1\n", 50);
    }
    //exit();
}

void programa2(int argc, char** argv) {
    (void)argc; (void)argv;
    for(int i = 0; i < 10; i++) {
        write("Processo rodando programa 2\n", 50);
    }
    exit();
}

void prog_count(int argc, char** argv) {
    if (argc < 2) {
        printf("Esse programa espera um argumento.\n");
        exit();
    }

    int limite = atoi(argv[1]);
    for(int i = 1; i < limite; i++)
        printf("%d...\n", i);
    printf("%d!!!\n", limite);
}

void prog_prime(int argc, char** argv) {
    if (argc < 2) {
        printf("Esse programa espera um argumento.\n");
        exit();
    }

    int n_primos = atoi(argv[1]);
    int n = 2;
    for (int i = 0; i < n_primos; n++) {
        char eh_primo = 1;
        for (int j = 2; j < n; j++) {
            eh_primo = (n % j) != 0;
            if (!eh_primo) break;
        }
        if (!eh_primo) continue;
        printf("Primo número %d: %d\n", i + 1, n);
        i++;
    }
}

void prog_multitask(int argc, char** argv) {
    (void)argc; (void)argv;
    puts("Processo pai iniciando...\n");
    volatile int pid1, pid2, pid3;

    pid1 = fork();
    printf("Filho 1: PID %d\n", pid1);
    if (!pid1) {
        puts("   -> Filho 1 nasceu!\n");
        for(volatile int delay = 0; delay < 5000000; delay++);
        puts("   <- Filho 1 finalizou!\n");
        exit();
    }

    pid2 = fork();
    printf("Filho 2: PID %d\n", pid2);
    if (!pid2) {
        puts("   -> Filho 2 nasceu!\n");
        for(volatile int delay = 0; delay < 5000000; delay++);
        puts("   <- Filho 2 finalizou!\n");
        exit();
    }

    pid3 = fork();
    printf("Filho 3: PID %d\n", pid3);
    if (!pid3) {
        puts("   -> Filho 3 nasceu!\n");
        for(volatile int delay = 0; delay < 5000000; delay++);
        puts("   <- Filho 3 finalizou!\n");
        exit();
    }

    puts("Pai esperando os filhos...\n");
    
    printf("Esperando 1: PID %d\n", pid1);
    waitpid(pid1);
    printf("Esperando 2: PID %d\n", pid2);
    waitpid(pid2);
    printf("Esperando 3: PID %d\n", pid3);
    waitpid(pid3);
    
    puts("Todos os filhos terminaram. Pai saindo.\n");
    exit();
}

void prog_memcpy(int argc, char** argv) {
    if (argc < 2) {
        puts("Esse programa espera pelo menos um argumento.\n");
        puts("OBS: Todo conteúdo após o comando será copiado para uma variável.\n");
        exit();
    }

    char copia[100];
    size_t usados = 0;
    copia[0] = '\0';
    printf("Antes da cópia: %s\n", copia);

    for (int i = 1; i < argc; i++) {
        size_t n = (size_t)strlen(argv[i]);
        size_t separador = (i > 1);

        if (usados + separador + n >= sizeof copia) {
            puts("Argumentos não cabem em copia.\n");
            return;
        }

        if (separador) copia[usados++] = ' ';
        memcpy(copia + usados, argv[i], n);
        usados += n;
    }

    copia[usados] = '\0';
    printf("Depois da cópia: %s\n", copia);
}
/* Produtor-consumidor com fila de mensagens.
 *
 * A fila de mensagens e o buffer limitado (MAX_MSG posicoes):
 *   - o produtor (processo filho) envia n itens e, no fim, uma mensagem
 *     de tipo PC_FIM avisando que acabou;
 *   - o consumidor (processo pai) recebe os itens em ordem ate o PC_FIM.
 * Como msgsnd/msgrcv nao bloqueiam, fila cheia (produtor) e fila vazia
 * (consumidor) sao tratadas tentando de novo: e espera ocupada, ate o
 * escalonador trocar de processo e o outro lado andar. */
#define PC_CHAVE 1234
#define PC_ITEM  1
#define PC_FIM   2
#define PC_PADRAO 30   /* mais que MAX_MSG, para o produtor encher a fila */

void prog_prodcons(int argc, char** argv) {
    int n = (argc >= 2) ? atoi(argv[1]) : PC_PADRAO;
    if (n <= 0) n = PC_PADRAO;

    int qid = msgget(PC_CHAVE);
    if (qid < 0) {
        printf("prodcons: msgget falhou (%d)\n", qid);
        exit();
    }
    printf("prodcons: %d itens, fila %d com %d posicoes\n", n, qid, MAX_MSG);

    volatile int pid = fork();
    if (!pid) {
        /* PRODUTOR */
        int cheia = 0;
        for (int item = 1; item <= n; item++) {
            int r;
            while ((r = msgsnd(qid, &item, sizeof(item), PC_ITEM)) == ERR_FILA_CHEIA) {
                if (!cheia) {
                    printf("   produtor: fila cheia, esperando o consumidor\n");
                    cheia = 1;
                }
            }
            if (r < 0) {
                printf("   produtor: erro %d no msgsnd\n", r);
                exit();
            }
            cheia = 0;
            printf("   produtor: produziu %d\n", item);
        }
        while (msgsnd(qid, 0, 0, PC_FIM) == ERR_FILA_CHEIA);  /* mensagem vazia: so o tipo importa */
        printf("   produtor: terminou\n");
        exit();
    }

    /* CONSUMIDOR */
    int item, r, recebidos = 0, esperado = 1, fora_de_ordem = 0;
    while (1) {
        r = msgrcv(qid, &item, sizeof(item), 0);
        if (r == ERR_FILA_VAZIA) continue;     /* nada ainda: tenta de novo */
        if (r < 0) {
            printf("consumidor: erro %d no msgrcv\n", r);
            break;
        }
        if (r == 0) break;                     /* mensagem vazia = PC_FIM */
        printf("consumidor: consumiu %d\n", item);
        if (item != esperado) fora_de_ordem = 1;
        esperado++;
        recebidos++;
    }

    waitpid(pid);
    msgclose(qid);
    printf("prodcons: %d de %d itens consumidos%s\n", recebidos, n,
           fora_de_ordem ? ", FORA DE ORDEM" : ", em ordem");
    exit();
}

void prog_exit(int argc, char** argv) {
    (void)argc; (void)argv;
    abort();
}

void prog_help(int argc, char** argv) {
    (void)argc; (void)argv;
    puts("Olá do UFSKernel!!\n");
    puts("Aqui está a lista de comandos e programas existentes:\n");
    for(int i = 0; program_table[i].name; i++) {
        printf("    %s : %s\n", program_table[i].name, program_table[i].description);
    }
}

void prog_evento(int argc, char** argv) {
    puts(" _____________________________________________________________________\n");
    puts("|  ┆　┆　┆　┆　┆                                                      |\n");
    puts("|  ┆　┆  ࣪ ˖☆ ࣪⭑┆ ݁˖ .☆ . ݁           __     _                        _   |\n");
    puts("| ☆⊹ ࣪ ┆ ˖ ࣪　⊹ ࣪ ★ ⋆.˚  ⊹ ࣪   _   _ / _|___| | _____ _ __ _ __   ___| |  |\n");
    puts("|    ࣪ ˖⋆˚★ ₊ ⊹　  ࣪˖ ࣪ ₊  ࣪  | | | | |_/ __| |/ / _ \\ '__| '_ \\ / _ \\ |  |\n");
    puts("| . ݁　⊹ ࣪ ˖　　　 ࣪ ˖       | |_| |  _\\__ \\   <  __/ |  | | | |  __/ |  |\n");
    puts("|　　.                     \\__,_|_| |___/_|\\_\\___|_|  |_| |_|\\___|_|  |\n");
    puts("|　　.                                                                |\n");

    if(argc == 1){
        puts("\\_____________________________________________________________________/\n");
        return;
    }

    const char* whitespace = "|                                                                     |\n";
    puts("|  _________________________________________________________________  |\n");
    puts(whitespace);
    printf("|  ~ > evento: %s%s", argv[1], whitespace + strlen(argv[1]) + 15);

    if(argc >= 3){
        puts("|                                                                     |\n");
        printf("|  ~ > quando e onde: %s%s", argv[2], whitespace + strlen(argv[2]) + 22);
    }

    puts("\\_____________________________________________________________________/\n");
}



void prog_sem(int argc, char** argv){
    (void)argc; (void)argv;

    puts("Um processo produtor cria um semáforo 'Semaforo1'.\n");
    sleep(3000);

    sem_t* semaforo = sem_open("Semaforo1", SEM_CREATE, 0);
    puts("Semáforo criado!\n");
    sleep(3000);

    puts("Agora o processo produtor cria 3 processos filhos consumidores.\n");

    int pid1 = fork();
    if(!pid1){
        char *consumidor = "consumidor1";

        sem_t* semfilho1 = sem_open("Semaforo1", 0, 0);
        printf("Processo %s se conecta ao semáforo 'Semaforo1'.\n", consumidor);

        for(int i = 0; i < 3; i++){
            sleep(2000);

            printf("Processo %s aguarda no semáforo...\n", consumidor);
            sem_wait(semfilho1);
            printf("Processo %s ganha a vez!\n", consumidor);

            sleep(1000);
            printf("Processo %s trabalhando...\n", consumidor);

            sleep(6000);
            printf("Processo %s consumiu e produziu: %d vezes!\n", consumidor, i+1);
        }

        sleep(3000);
        printf("Processo %s finalizou todo o trabalho.\n", consumidor);
        exit();
    }

    int pid2 = fork();
    if(!pid2){
        char *consumidor = "consumidor2";

        sem_t* semfilho2 = sem_open("Semaforo1", 0, 0);
        printf("Processo %s se conecta ao semáforo 'Semaforo1'.\n", consumidor);

        for(int i = 0; i < 3; i++){
            sleep(2000);

            printf("Processo %s aguarda no semáforo...\n", consumidor);
            sem_wait(semfilho2);
            printf("Processo %s ganha a vez!\n", consumidor);

            sleep(1000);
            printf("Processo %s trabalhando...\n", consumidor);

            sleep(9000);
            printf("Processo %s consumiu e produziu: %d vezes!\n", consumidor, i+1);
        }

        sleep(3000);
        printf("Processo %s finalizou todo o trabalho.\n", consumidor);
        exit();
    }

    int pid3 = fork();
    if(!pid3){
        char *consumidor = "consumidor3";

        sem_t* semfilho3 = sem_open("Semaforo1", 0, 0);
        printf("Processo %s se conecta ao semáforo 'Semaforo1'.\n", consumidor);

        for(int i = 0; i < 3; i++){
            sleep(2000);

            printf("Processo %s aguarda no semáforo...\n", consumidor);
            sem_wait(semfilho3);
            printf("Processo %s ganha a vez!\n", consumidor);

            sleep(1000);
            printf("Processo %s trabalhando...\n", consumidor);
            sleep(10000);

            printf("Processo %s consumiu e produziu: %d vezes!\n", consumidor, i+1);
        }

        sleep(3000);
        printf("Processo %s finalizou todo o trabalho.\n", consumidor);
        exit();
    }

    for(int i = 0; i < 9; i++){
        sleep(5000);
        puts("Produtor produziu um produto!\n");
        sem_post(semaforo);
    }
    puts("Processo produtor terminou todo o trabalho!\n");    

    waitpid(pid1); waitpid(pid2); waitpid(pid3);

    sem_destroy(semaforo);

    puts("Programa encerrando.\n");
    exit();
}

void prog_shm(int argc, char** argv){
    (void)argc; (void)argv;

    puts("Dois processos irão acessar a mesma região de memória...\n");
    sleep(3000);
    puts("Um deles escreve uma mensagem em um endereço, e quando finaliza sinaliza em um endereço da memória compartilhada com um caractere especial\n");
    sleep(4000);
    puts("O outro processo aguarda pela sinalização, e quando a identifica ele imprime a mensagem escrita pelo primeiro processo\n");    
    sleep(4000);

    shm_create("mem1", SHM_CREATE, 3000);
    puts("Processo 1 cria o espaço de memória compartilhada e obtém acesso!\n");
    sleep(3000);

    char* inicio1 = (char*)shm_map("mem1", 0, 3000);
    
    int pid = fork();
    if(!pid){
        char* inicio2 = shm_map("mem1", 0, 3000);
        puts("Processo 2 obtém acesso!\n");
        sleep(3000);
        while(inicio2[27] != '*'){
            puts("Processo 2 esperando...\n");
            sleep(3000);
        }
        puts("Processo 2 identificou o caractere!\n");
        sleep(3000);
        puts("Imprimindo mensagem:\n");
        sleep(3000);
        printf("%s\n", inicio2);
        sleep(3000);
        puts("Fim!\n");
        exit();
    }

    int count = 5;
    for(char i = 'a'; i <= 'z'; i++){
        if(count++ == 5){
            count = 0;
            puts("Processo 1 escrevendo...\n");
            sleep(2000);
        }
        *inicio1++ = i;
    }

    *inicio1++ = '\0';
    *inicio1 = '*';
    
    puts("Processo 1 terminou!\n");

    waitpid(pid);
    shm_destroy("mem1");
    exit();
}

void prog_shell(int argc, char** argv) {
    (void)argc; (void)argv;

    #define MAX_COMMAND 256
    #define MAX_WORD 64

    char command[MAX_COMMAND];
    char* child_argv[MAX_WORD];
    int pid, waitForChild = 1;

    while(1){
        puts("> ");
        gets(command);

        int child_argc = 0;
        char* p = command;
        char aspas = 0;
        while(*p && *p != '\n'){
            while(*p == ' ') p++;
	    if(!aspas && *p == '"') {aspas = 1; p++;}
            child_argv[child_argc] = p;
            child_argc++;
            while(*p && (*p != ' ' || aspas) && (*p != '"' || !aspas) && *p != '\n') p++;
            if(*p != ' ' && *p != '"') continue;
	    if(*p == '"') aspas = 0;
            *p = 0;
            p++;
            while(*p == ' ') p++;
        }
        child_argv[child_argc] = 0;
        if(!child_argc) continue;

        for(int i = 0; i < MAX_WORD; i++)
            if(child_argv[child_argc - 1][i] == '\n') { child_argv[child_argc - 1][i] = 0; break; }

        if(!strcmp(child_argv[child_argc - 1], "&")){
            waitForChild = 0;
            child_argc--;
            child_argv[child_argc] = 0;
        }

        pid = fork();
        if(pid){
            if(waitForChild) waitpid(pid); 
            else waitForChild = 1;
        } else {
            for(int i = 0; program_table[i].name; i++){
                if(strcmp(*child_argv, program_table[i].name)) continue;
                exec(program_table[i].func, child_argc, child_argv);
            }
            puts("Erro ao executar comando!\n");
            exit();
        }
    }
}
