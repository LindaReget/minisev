#include "h.h"

void rio_init(struct Riostat *grio, int fd){
    grio->buf = malloc(MAXLINE);
    grio->led = 0;
    grio->end = 0;
    grio->fd = fd;
    if(grio->buf == NULL){ printf("Error in malloc()\n"); exit(0); }
}

void rio_free(struct Riostat *grio){ free(grio->buf); }

int rio_readline(struct Riostat *grio, char *buf){
    int i = 0;
    while(1){
        int newline, j;
        for(newline = j = 0; grio->led != grio->end && !newline; ){
            buf[i + j] = grio->buf[grio->led];
            if(grio->buf[grio->led] == '\n'){ newline = 1; }
            ++grio->led;
            ++j;
        }
        if(newline){ buf[i + j] = '\0'; return i + j; }
        else{ grio->led = 0; grio->end = 0; i += j; }
        
        grio->end = read(grio->fd, grio->buf, MAXLINE);
        if(grio->end < 0){
            if(errno == EINTR){ grio->end = 0; continue; }
            else{ printf("Error in read(): %s\n", strerror(errno)); exit(1); }
        }
        else if(grio->end == 0){ return 0; }
    }
}

int readA(int fd, char *buf, int buflen){
    int count, max = buflen;
    while(count = read(fd, buf, max - 1)){
        if(errno == EINTR && count < 0){ continue; }
        else if(count < 0){ printf("Error in read()\n"); return -1; }

        max -= count;
        buf += count;
        if(max == 1){ break; }
    }
    buf[0] = '\0';
    return buflen - max;
}

int writeA(int fd, char *buf, int buflen){
    int count = 1;
    while(count && buflen != 0){
        count = write(fd, buf, buflen);
        if(count < 0){
            if(errno == EINTR){ continue; }
            else{ return -1; }
        }
        else{ buf += count; buflen -= count; }
    }
    return 0;
}