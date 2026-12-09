#ifndef STRINGUTILS_H
#define STRINGUTILS_H
#include <types.h>

int strcmp(const char *s1, const char *s2);
int strlen(const char* s);
int atoi(char* str);
char* strcpy(char* dest, char* origem);
void* memcpy(void* restrict dest, const void* restrict src, size_t count);

#endif
