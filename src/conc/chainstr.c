#include <conc/chainstr.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

void chanstr_init(chain_string* cs)
{
  cs->head = cs->tail = cs->count = 0;
  

  pthread_mutex_init(&cs->lock, NULL);
  pthread_cond_init(&cs->not_full, NULL);
  pthread_cond_init(&cs->not_empty, NULL);
}

void chanstr_send(chain_string* cs, const char* msg)
{
  pthread_mutex_lock(&cs->lock);

  // buffer is full
  while(cs->count == BUFF_SIZE) pthread_cond_wait(&cs->not_full, &cs->lock);

  cs->buff[cs->tail] = strdup(msg);
  cs->tail = (cs->tail+1) % BUFF_SIZE;
  cs->count++;

  pthread_cond_signal(&cs->not_empty);
  pthread_mutex_unlock(&cs->lock);
}

char* chanstr_rcv(chain_string* cs)
{
  pthread_mutex_lock(&cs->lock);
  char* result;

  while(cs->count == 0) pthread_cond_wait(&cs->not_empty, &cs->lock);

  result = strdup(cs->buff[cs->head]);

  free(cs->buff[cs->head]);

  cs->head = (cs->head+1) % BUFF_SIZE;
  cs->count--;

  pthread_cond_signal(&cs->not_full);
  
  pthread_mutex_unlock(&cs->lock);

  return result;
}
