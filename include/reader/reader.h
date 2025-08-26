#ifndef __TCP_READER__
#define __TCP_READER__

#include <conc/chainstr.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

typedef struct __line__ {
  char* buffer;
  size_t curr_size;
  size_t max_size;
} line;

line* line_init();

void cat_append(line* target, uint8_t* buffer, size_t len);

void cat_line(line* target);

void line_clear(line* target);

int line_parse(uint8_t* src, uint8_t* dest);

char* fetch(chain_string* cs);

void store(int fd, chain_string* cs);

#endif
