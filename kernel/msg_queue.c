// Implementacao da fila circular de mensagens

// TODO: adicionar as funcoes em messages.h

#include "messages.h"
#include <stringutils.h>

/* head e tail estao sempre entre 0 e MAX_MSG - 1 */

int msgq_insert(struct msg_queue *q, const struct msg *m) {
  if (q->count >= MAX_MSG) {
    return ERR_FILA_CHEIA;
  }

  /* insere a mensagem no tail e avanca, voltando ao inicio do vetor */
  memcpy(&q->msgs[q->tail], m, sizeof(struct msg));
  q->tail = (q->tail + 1) % MAX_MSG;
  q->count++;

  return 0;
}

int msgq_find(struct msg_queue *q, int type) {
  if (q->count <= 0) return ERR_FILA_VAZIA;
  for (unsigned i = 0; i < q->count; i++) {
    int msg_index = (q->head + i) % MAX_MSG;
    if (q->msgs[msg_index].type == type) {
      return msg_index;
    }
  }
  return ERR_MSG_NAO_ENCONTRADA;
}

/* Remove a mensagem do indice pos (indice absoluto no vetor, como o
 * retornado por msgq_find) e copia para out.
 * Retorna 0 em caso de sucesso ou ERR_FILA_VAZIA. */
int msgq_remove(struct msg_queue *q, unsigned pos, struct msg *out) {
  if (q->count <= 0) {
    return ERR_FILA_VAZIA;
  }

  unsigned head = q->head;
  unsigned tail = q->tail;

  /* copia a mensagem para out */
  memcpy(out, &q->msgs[pos], sizeof(struct msg));

  if (pos == head) {
    /* mensagem na cabeca: basta avancar o head, o slot sera sobrescrito */
    q->head = (head + 1) % MAX_MSG;
  } else {
    /* mensagem no meio: desloca para tras as mensagens depois de pos */
    unsigned depois = q->count - 1 - ((pos + MAX_MSG - head) % MAX_MSG);
    unsigned atual = pos;
    for (unsigned i = 0; i < depois; i++) {
      unsigned prox = (atual + 1) % MAX_MSG;
      memcpy(&q->msgs[atual], &q->msgs[prox], sizeof(struct msg));
      atual = prox;
    }
    
    q->tail = (tail + MAX_MSG - 1) % MAX_MSG;
  }

  q->count--;

  return 0;
}