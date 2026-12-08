/* Modulo de mensagens do IPC */

/* Um processo se comunica com outro por meio de mensagens */
/* Ambos processos decidem em uma lista de mensagem para se comunicar */
/* Existe uma tabela de listas de mensagens */
/* Quando processos querem se comunicar precisam criar uma lista de mensagem */

#include "messages.h"
#include <kstdio.h>
#include <stringutils.h>
#include <types.h>

/* Cria 8 filas de mensagem */
static struct msg_queue msg_queues[MAX_MSG_QUEUES] = {0};

/* funcoes de erro */

int check_msg_send(int qid, const void *buf, unsigned size, int type) {
  if (qid < 0 || qid >= MAX_MSG_QUEUES) return ERR_QID_INVALIDO;
  if (!msg_queues[qid].used) return ERR_FILA_NAO_INICIALIZADA;
  if (size > 0 && buf == NULL) return ERR_BUF_INVALIDO;
  if (size > MAX_MSG_SIZE) return ERR_TAM_MSG_INVALIDO; /* size e unsigned: nunca e negativo */
  if (type <= 0) return ERR_TIPO_INVALIDO;              /* 0 e reservado no msgrcv (qualquer tipo) */

  return 0;
}

int check_msg_receive(int qid, const void *buf, unsigned size, int type) {
  if (qid < 0 || qid >= MAX_MSG_QUEUES) return ERR_QID_INVALIDO;
  if (!msg_queues[qid].used) return ERR_FILA_NAO_INICIALIZADA;
  if (buf == NULL) return ERR_BUF_INVALIDO;
  if (type < 0) return ERR_TIPO_INVALIDO; /* 0 = qualquer tipo, > 0 = tipo especifico */
  (void)size; /* comparado com o tamanho da mensagem em sys_msgrcv, depois de acha-la */

  return 0;
}

int sys_msgget(int key) {
  int free_slot = -1;

  for (int i = 0; i < MAX_MSG_QUEUES; i++) {
    if (msg_queues[i].used && msg_queues[i].key == key) { /* hit */
      return i;
    }
    if (msg_queues[i].used == 0 && free_slot == -1) { /* primeiro espaco vazio */
      free_slot = i;
    }
  }

  if (free_slot != -1) { /* cria uma fila se houver espaco vazio */
    msg_queues[free_slot].key = key;
    msg_queues[free_slot].used = 1;
    msg_queues[free_slot].count = 0;
    msg_queues[free_slot].head = 0;
    msg_queues[free_slot].tail = 0;
    return free_slot;
  }

  /* nao ha espacos livre na tabela: retorna erro */
  return ERR_TABELA_CHEIA;
}

// Essa funcao eh pra fechar uma fila que estava em uso (simples, considera que quando ela for aberta de novo seu conteudo vai ser substituido por isso so mexe na variavel used)
int sys_msgclose(int qid) {
  if (qid < 0 || qid >= MAX_MSG_QUEUES) return ERR_QID_INVALIDO;
  msg_queues[qid].used = 0;
  return 0;
}

int sys_msgsnd(int qid, const void *buf, unsigned size, int type) {
  /* checa os erros de envio */
  int error = check_msg_send(qid, buf, size, type);
  if (error != 0) {
    return error;
  }

  /* salvamos as informacoes em um endereco temporario */
  struct msg temp_msg;
  temp_msg.size = size;
  temp_msg.type = type;
  memcpy(temp_msg.buf, buf, size); // antes era "sizeof(void)" ao inves de "size", mas sizeof(void) == 1, entao so copiava 1 byte

  #pragma region SECAO_CRITICA
  /* tenta inserir a mensagem na fila */
  int out = msgq_insert(&msg_queues[qid], &temp_msg);
  #pragma endregion

  return out;
}

int sys_msgrcv(int qid, void *buf, unsigned size, int type) {
  /* checa os erros de recebimento */
  int error = check_msg_receive(qid, buf, size, type);
  if (error != 0) {
    return error;
  }

  struct msg_queue *q = &msg_queues[qid];
  struct msg m;

  #pragma region SECAO_CRITICA
  /* busca, checagem de tamanho e remocao juntas: entre elas a fila nao pode mudar */
  if (q->count == 0) { /* fila vazia: nao ha mensagem no head para ler */
    return ERR_FILA_VAZIA;
  }

  int pos = q->head; /* default: pega a primeira mensagem da fila */
  if (type > 0) {    /* se o tipo for maior que 0, procura a primeira mensagem do tipo especificado */
    pos = msgq_find(q, type);
    if (pos < 0) {   /* se nao encontrou, retorna erro */
      return pos;
    }
  }

  if (q->msgs[pos].size > size) { /* buffer menor que a mensagem: erro, mensagem fica na fila */
    return ERR_TAM_BUF_PEQUENO;
  }

  error = msgq_remove(q, pos, &m);
  if (error != 0) {
    return error;
  }
  #pragma endregion

  memcpy(buf, m.buf, m.size); /* copia a mensagem (copia local m) para o buffer do processo */

  return m.size;
}