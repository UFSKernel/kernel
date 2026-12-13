#include <kstdio.h>
#include <syscall.h>
#include <interrupts_handler.h>
#include <timer.h>
#include <pmm.h>
#include <VMM.h>
#include <process.h>
#include <scheduler.h>
#include <programas.h>
#include <teste_io.h>
#include <messages.h>
#include <stringutils.h>
#include <virtio.h>

extern page_directory_t *vmm_get_kernel_directory(void);

/* auxiliar dos testes de mensagens: compara o obtido com o esperado */
static int msg_testes_falhos = 0;
static void msg_check(const char *desc, int obtido, int esperado) {
    if (obtido == esperado) {
        kprintf("  [OK] %s\n", desc);
    } else {
        kprintf("  [FALHOU] %s\n", desc);
        msg_testes_falhos++;
    }
}

void kmain(void) {
    setup_core_for_irq();
    // Inicialização do GIC e interrupção por timer
    kputs("Configurando GIC e Timer...\n");
    init_gic();

    init_timer();

    kstdio_init();

    // TESTES DO GERENCIADOR DE MEMÓRIA //
    //Testando o Gerenciador Físico (PMM)
    kputs("Inicializando PMM\n");
    pmm_init(); 
    kputs("Pedindo uma pagina fisica\n");
    void* phys_page = pmm_alloc_block();
    //Testando a Ativação da MMU (VMM Init)
    kputs("\nInicializando VMM e ativando MMU\n");
    vmm_init();
    kputs("Rodando em modo de Memoria Virtual.\n");
    //Testando o Mapeamento de Página
    kputs("\n[3] Testando mapeamento (Virtual -> Fisico)...\n");
    // Pegamos o diretório do kernel e escolhemos um endereço virtual qualquer
    page_directory_t *kernel_dir = vmm_get_kernel_directory();
    uintptr_t virtual_addr = 0xCAFE0000; 
    vmm_map_page(kernel_dir, virtual_addr, (uintptr_t)phys_page, VMM_PAGE_PRESENT | VMM_PAGE_WRITABLE);
    kputs("Escrevendo e lendo do endereco virtual 0xCAFE0000\n");
    // Criamos um ponteiro para a memória virtual, onde vamos escrever e tentar ler pra ver se deu certo
    volatile char *mem_teste = (volatile char *)virtual_addr;
    mem_teste[0] = 'V';
    mem_teste[1] = 'M';
    mem_teste[2] = 'M';
    mem_teste[3] = ' ';
    mem_teste[4] = 'O';
    mem_teste[5] = 'K';
    mem_teste[6] = '!';
    mem_teste[7] = '\n';
    mem_teste[8] = '\0';
    kputs("Resultado da leitura: ");
    kputs((const char *)mem_teste);
    // FIM DOS TESTES DO GERENCIADOR DE MEMORIA //

    // TESTES DAS FILAS DE MENSAGENS (IPC)
    kputs("\nTestando filas de mensagens (IPC)\n");
    {
        char buf[MAX_MSG_SIZE];
        int r;

        int qid = sys_msgget(42);
        msg_check("msgget cria fila", qid >= 0, 1);
        msg_check("msgget com a mesma chave devolve a mesma fila", sys_msgget(42), qid);

        msg_check("msgsnd tipo 1", sys_msgsnd(qid, "primeira", 9, 1), 0);
        msg_check("msgsnd tipo 2", sys_msgsnd(qid, "segunda", 8, 2), 0);
        msg_check("msgsnd tipo 1", sys_msgsnd(qid, "terceira", 9, 1), 0);

        // busca por tipo: a mensagem de tipo 2 esta no meio da fila
        r = sys_msgrcv(qid, buf, MAX_MSG_SIZE, 2);
        msg_check("msgrcv tipo 2 devolve o tamanho", r, 8);
        msg_check("msgrcv tipo 2 devolve \"segunda\"", strcmp(buf, "segunda"), 0);

        // type 0: ordem FIFO das que sobraram
        sys_msgrcv(qid, buf, MAX_MSG_SIZE, 0);
        msg_check("msgrcv tipo 0 devolve \"primeira\"", strcmp(buf, "primeira"), 0);
        sys_msgrcv(qid, buf, MAX_MSG_SIZE, 0);
        msg_check("msgrcv tipo 0 devolve \"terceira\"", strcmp(buf, "terceira"), 0);

        // casos de erro
        msg_check("fila vazia", sys_msgrcv(qid, buf, MAX_MSG_SIZE, 0), ERR_FILA_VAZIA);
        msg_check("qid invalido", sys_msgsnd(99, "x", 1, 1), ERR_QID_INVALIDO);
        msg_check("mensagem maior que o maximo", sys_msgsnd(qid, buf, MAX_MSG_SIZE + 1, 1), ERR_TAM_MSG_INVALIDO);
        msg_check("tipo invalido no envio", sys_msgsnd(qid, "x", 1, 0), ERR_TIPO_INVALIDO);
        msg_check("tipo invalido no recebimento", sys_msgrcv(qid, buf, MAX_MSG_SIZE, -1), ERR_TIPO_INVALIDO);
        msg_check("buffer nulo", sys_msgsnd(qid, NULL, 5, 1), ERR_BUF_INVALIDO);

        sys_msgsnd(qid, "abcdefghij", 10, 3);
        msg_check("buffer pequeno", sys_msgrcv(qid, buf, 4, 3), ERR_TAM_BUF_PEQUENO);
        msg_check("mensagem continua na fila apos buffer pequeno", sys_msgrcv(qid, buf, MAX_MSG_SIZE, 3), 10);
        sys_msgsnd(qid, "x", 1, 1); /* fila nao vazia, mas sem mensagem de tipo 7 */
        msg_check("tipo nao encontrado", sys_msgrcv(qid, buf, MAX_MSG_SIZE, 7), ERR_MSG_NAO_ENCONTRADA);
        sys_msgrcv(qid, buf, MAX_MSG_SIZE, 0); /* esvazia a fila de novo */

        // fila cheia e volta do vetor circular
        for (int i = 0; i < MAX_MSG; i++) sys_msgsnd(qid, "x", 1, 1);
        msg_check("fila cheia", sys_msgsnd(qid, "x", 1, 1), ERR_FILA_CHEIA);
        for (int i = 0; i < MAX_MSG; i++) sys_msgrcv(qid, buf, MAX_MSG_SIZE, 0);
        msg_check("fila esvaziada apos dar a volta", sys_msgrcv(qid, buf, MAX_MSG_SIZE, 0), ERR_FILA_VAZIA);

        // fecha a fila para nao deixar estado para os programas
        msg_check("msgclose", sys_msgclose(qid), 0);
        msg_check("envio para fila fechada", sys_msgsnd(qid, "x", 1, 1), ERR_FILA_NAO_INICIALIZADA);

        if (msg_testes_falhos == 0) kputs("Filas de mensagens: todos os testes passaram.\n");
        else kputs("Filas de mensagens: algum teste falhou.\n");
    }
    // FIM DOS TESTES DAS FILAS DE MENSAGENS //

    // TESTES DA PLACA DE REDE //
    kputs("Iniciando placa de rede.\n");
    int16_t virtio = virtio_net_init();
    if(virtio == 1){
        kputs("Placa de rede iniciada.\n");
    }
    
    else
        kputs("Placa de rede não encontrada, inicie com make run-net!\n");
    
    // FIM DOS TESTES DA PLACA DE REDE //



    kputs("Executando em modo ARM bare-metal no QEMU.\n");
    kputs("Iniciando shell...\n");
    kputs("Tente digitar help\n\n\n");

    first_process(prog_init_idle);

    return;
}


