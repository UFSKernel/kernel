#include <stringutils.h>
#include <types.h>

// Implementacao basica do strcomp
int strcmp(const char *s1, const char *s2) {
  while (*s1 && (*s1 == *s2)) {
    s1++;
    s2++;
  }
  return *(const unsigned char *)s1 - *(const unsigned char *)s2;
}

int strlen(const char* s){
    int len = 0;
    while(s[len]) len++;
    return len;
}

int atoi(char* str) {
  int sign = 1;
  char* p = str;
  int result = 0;

  while (*p == ' ') p++;

  if (*p == '-') {
    sign = -1;
    p++;
  }
  else if (*p == '+') p++;

  while (*p >= '0' && *p <= '9') {
    result = result * 10 + (*p - '0');
    p++;
  }

  return sign * result;
}

char* strcpy(char* dest, char* origem){
  char* inicio = dest;

  while(*origem != '\0'){
    *dest = *origem;
    dest++;
    origem++;
  }
  
  *dest = '\0';

  return inicio;
}
void* memcpy(void* restrict dest, const void* restrict src, size_t count) {
  /* 
   * DISCLAIMER
   * memcpy(), assim como em sistemas comuns, nao suporta sobreposicao de buffers.
   * Dessa forma, espere comportamentos imprevisiveis caso opte por tentar fazer
   * isso.
   * 
   * PARAMETROS
   * dest  - ponteiro para o objeto que recebera a copia
   * src   - ponteiro para o objeto copiado
   * count - numero de bytes a ser copiado
   */
  size_t i;

  // copia rapida (4 bytes)
  if ((uintptr_t)dest % sizeof(long) == 0 &&
      (uintptr_t)src  % sizeof(long) == 0 &&
      count % sizeof(long) == 0) {
    long* d       = dest;
    const long* s = src;

    for (i = 0; i < count / sizeof(long); i++)
      d[i] = s[i];
  }
  // copia lenta
  else {
    char* d       = dest;
    const char* s = src;

    for (i = 0; i < count; i++)
      d[i] = s[i];
  }

  return dest;
}
