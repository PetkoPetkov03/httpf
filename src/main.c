#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <string.h>
#include <conc/chainstr.h>

typedef struct __line__ {
  char* buffer;
  size_t curr_size;
  size_t max_size;
} line;

line* line_init() {
  line* new_line = (line*)malloc(sizeof(line));

  if(new_line == NULL) {
    perror("new line struct error");
    exit(1);
  }

  new_line->max_size = 8;
  new_line->curr_size = 0;
  new_line->buffer = (char*)malloc(sizeof(char)*new_line->max_size);

  memset(new_line->buffer, 0, new_line->max_size);

  return new_line;
}

void line_append(line* target, uint8_t* buffer, size_t len) {
  if(target->curr_size + len + 1 >  target->max_size) {
    target->max_size *= 2;

    char* new_buffer = (char*)realloc((target->buffer), target->max_size);

    if(!new_buffer) {
      perror("buffer reacloc failed");
      free(target->buffer);
      free(target);
      exit(1);
    }

    target->buffer = new_buffer;
  }

  memcpy(target->buffer + target->curr_size, buffer, len);
  target->curr_size += len;
  target->buffer[target->curr_size] = '\0';
}

void cat_line(line* target) {
  printf("read line: %s", target->buffer);
}

void line_clear(line* target) {
  target->curr_size = 0;
  target->max_size = 8;
  target->buffer[0] = '\0';
}

void line_free_buff(line* target) {
  free(target->buffer);
}

int line_parse(uint8_t* src, uint8_t* dest) {
  int trigger = 0;
  char* newline_pos = strchr((char*)src, '\n');

  if(newline_pos != NULL && *(newline_pos + 1) != '\0') {
    strcpy((char*)dest, newline_pos+1);
    size_t index = newline_pos - (char*)src;

    if(index < sizeof(src)) {
      memset(&src[index], 0, sizeof(src) - index);
    }
    trigger = 1;
  }else {
    size_t dest_size = sizeof(dest);
    memset(dest, 0, dest_size);
  }

  return trigger;
}

void store(int fd)
{
  line* bline = line_init();
  uint8_t buff[8];
  ssize_t len;

  while ((len = read(fd, buff, sizeof(buff))) > 0) {
    size_t start = 0;
    for (ssize_t i = 0; i < len; i++) {
      if (buff[i] == '\n') {
        // append chunk including newline
        line_append(bline, buff + start, i - start + 1);
        cat_line(bline);
        line_clear(bline);
        start = i + 1;
      }
    }
    // leftover after last newline
    if (start < len) {
      line_append(bline, buff + start, len - start);
    }
  }

  // flush last line if file didn’t end with '\n'
  if (bline->curr_size > 0) {
    cat_line(bline);
  }

  line_free_buff(bline);
  free(bline);
}

int main(void)
{
  int fd = open("file.txt", O_RDONLY);

  /* int sockfd; */
  /* struct sockaddr_in serv_address; */

  /* sockfd = socket(AF_INET, SOCK_STREAM, 0); */

  /* if(sockfd < 0) { */
  /*   perror("socket init failed"); */
  /*   exit(1); */
  /* } */

  /* serv_address.sin_family = AF_INET; */
  /* serv_address.sin_port = htons(8080); */

  /* if(inet_pton) */
  
  store(fd);
  close(fd);
  return 0;
}
