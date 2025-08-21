#ifndef __CHAINSTR__
#define __CHAINSTR__

#include <stdlib.h>
#include <pthread.h>

#define BUFF_SIZE 5

typedef struct __chain_string__ {
  char* buff[BUFF_SIZE];
  int head, tail,count;
  pthread_mutex_t lock;
  pthread_cond_t not_empty;
  pthread_cond_t not_full;
} chain_string;

void chanstr_init(chain_string* cs);

void chanstr_send(chain_string* cs, const char* msg);

char* chanstr_rcv(chain_string* cs);

#endif
