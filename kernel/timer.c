#include <interrupts_handler.h>
#include <kstdio.h>
#include <timer.h>
#include <vboard.h>
#include <scheduler.h>
#include <types.h>

#define THOUSAND_MILLISECS 1000

#define QUEUE_NODE_MAX 20

typedef struct queue_node queue_node;

struct queue_node{
    queue_node* next;
    process proc;
    uint32_t wakeup_time;
    char used; // Enquanto nao temos malloc
};

struct queue{
    queue_node* first;
    int size;
};

struct queue sleeping_queue = {0};

struct queue_node queue_nodes[QUEUE_NODE_MAX];

// Armazena o numero do tick atual
uint32_t current_ticks = 0;

int clean(queue_node* node){
  if(node == NULL) return -1;

  node->used = 0;
  return 0;
}

int empty(struct queue queue){
  return queue.size == 0;
}

// Funcao para inserir em uma fila ordenada em ordem crescente
int insert(process proc, uint32_t wait_time, struct queue* queue){
  queue_node* node = NULL;

  // Sera substituido por um malloc
  for(int i = 0; i < QUEUE_NODE_MAX; i++){
    if(!queue_nodes[i].used){
      node = &queue_nodes[i];
      node->used = 1;
      break;
    }
  }

  if(node == NULL) return -1;

  node->proc = proc;
  // O tempo de acordar e igual ao tempo de espera em ticks mais o numero do tick atual
  node->wakeup_time = wait_time + current_ticks;

  queue_node **link = &queue->first;

  // Descobre a posicao de insercao
  while(*link != NULL && (*link)->wakeup_time < node->wakeup_time){
    link = &(*link)->next;
  }

  node->next = *link;
  *link = node;

  queue->size++;

  return 0;
}

// Funcao para remover o primeiro da fila
int dequeue(struct queue* queue){
  if(empty(*queue)) return -1;
  
  queue_node* aux = queue->first;
  
  queue->first = queue->first->next;
  
  clean(aux);

  queue->size--;

  return 0;
}

// Funcao para acordar processos que esperaram o quanto queriam
void timeout_check(){
  if(empty(sleeping_queue)) return;
  if(current_ticks < sleeping_queue.first->wakeup_time) return;

  // Acorda e remove processo da fila
  sleeping_queue.first->proc->state = READY;
  dequeue(&sleeping_queue);
  // Chamada recursiva para ver se o proximo processo tambem pode acordar
  timeout_check();
}

int sys_sleep(uint32_t time){
  if(time == 0) return 0;
  
  // Calcula o tempo de bloqueio em ticks do timer
  uint32_t ticks = (time * SYSTEM_HZ + (THOUSAND_MILLISECS - 1)) / THOUSAND_MILLISECS;
  
  if(insert(current, ticks, &sleeping_queue) != 0) return -1;
  
  current->blocked_by = BT_TIMER;
  current->state = BLOCKED;
  pcb_elect();
  return 0;
}


static uint32_t ticks_p_q = 0;


static inline uint32_t read_cntfrq(void) {
  uint32_t val;
  // no boot (ARM>=7) grava a frequencia do clock base no registrador CNTFRQ
  // (Counter Frequency)
  __asm__ volatile("mrc p15, 0, %0, c14, c0, 0" : "=r"(val));
  return val;
}

// função que será chamada quando a interrupção for ativada
static void timer_callback(void) {
  //kputs(">>> TICK DO TIMER <<<\n");

  // recarrega o timer
  __asm__ volatile("mcr p15, 0, %0, c14, c2, 0" ::"r"(ticks_p_q));

  current_ticks++;
  timeout_check();

  // é aqui que o código fará a chamada para o
  // escalonador
  pcb_elect();
}

void init_timer(void) {
  uint32_t hardware_freq = read_cntfrq();
  // quantos ticks formam um quantum no sistema
  ticks_p_q = hardware_freq / SYSTEM_HZ;

  // inicializa o timer com ticks_p_q
  __asm__ volatile("mcr p15, 0, %0, c14, c2, 0" ::"r"(ticks_p_q));
  uint32_t ctl = 1;
  __asm__ volatile("mcr p15, 0, %0, c14, c2, 1" ::"r"(ctl));

  // Toda interrupção deve se registrar no despachante do GIC
  if (!register_interrupt_handler(TIMER_IRQ, timer_callback))
    kputs("Registrando timer no GIC...\n");
  else
    kputs("Erro ao registrar timer no GIC!\n");

  // ativando a interrupção apos registrar
  gic_enable_interrupt(TIMER_IRQ);
}

void disable_timer(void) {
  gic_disable_interrupt(TIMER_IRQ);

  // 0 no registrador de controle (c14, c2, 1) para parar o timer
  uint32_t ctl = 0;
  __asm__ volatile("mcr p15, 0, %0, c14, c2, 1" ::"r"(ctl));

  register_interrupt_handler(TIMER_IRQ, 0);

  kputs("Timer desativado com sucesso!\n");
}




