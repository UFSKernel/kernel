#ifndef MESSAGE_H
#define MESSAGE_H

#define MAX_MSG_QUEUES	8
#define MAX_MSG			16
#define MAX_MSG_SIZE	64

#define ERR_TABELA_CHEIA -2
#define ERR_FILA_CHEIA -3
#define ERR_QID_INVALIDO -4
#define ERR_FILA_NAO_INICIALIZADA -5
#define ERR_BUF_INVALIDO -6
#define ERR_TAM_MSG_INVALIDO -7
#define ERR_MSG_NAO_ENCONTRADA -8
#define ERR_FILA_VAZIA -9
#define ERR_TAM_BUF_PEQUENO -10
#define ERR_TIPO_INVALIDO -11

struct msg {
	int type;
	unsigned size;
	unsigned char buf[MAX_MSG_SIZE];
};

struct msg_queue {
	int key;
	int used;
	unsigned count;
	struct msg msgs[MAX_MSG];
	int head;
	int tail;
};


// TODO: adicionar as chamadasa de sistema a syscall table

/* messages.c */
int sys_msgget(int key);
int sys_msgsnd(int qid, const void *buf, unsigned size, int type);
int sys_msgrcv(int qid, void *buf, unsigned size, int type);
int sys_msgclose(int qid);
int check_msg_send(int qid, const void *buf, unsigned size, int type);
int check_msg_receive(int qid, const void *buf, unsigned size, int type);

/* msg_queue.c */
int msgq_find(struct msg_queue *q, int type);
int msgq_insert(struct msg_queue *q, const struct msg *m);
int msgq_remove(struct msg_queue *q, unsigned pos, struct msg *out);

#endif //MESSAGE_H
