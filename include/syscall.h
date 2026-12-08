#ifndef SYSCALL_H
#define SYSCALL_H

/*
Serve apenas como definição das funções que fazem chamadas de sistema,
permite o acesso delas a partir de código C.
*/

//int printf(const char *s);
int abort(void);

int fork(void);
void exec(void (*programa)(int, char**), int argc, char** argv);
void exit(void);
int waitpid(int pid);

int read(char* buffer, unsigned max_len);
int write(char* buffer, unsigned max_len);

/* mensagens (IPC) */
int msgget(int key);
int msgsnd(int qid, const void *buf, unsigned size, int type);
int msgrcv(int qid, void *buf, unsigned size, int type);
int msgclose(int qid);

#endif // SYSCALL_H
