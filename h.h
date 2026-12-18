#ifndef HHEADER

#include <stdlib.h>
#include <stdio.h>
#include <malloc.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <limits.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <dirent.h>

#define MAXLINE 2056

struct Riostat {
    char* buf;
    int led;
    int end;
    int fd;
};

int rio_readline(struct Riostat *grio, char *buf);
void rio_init(struct Riostat *grio, int fd);
void rio_free(struct Riostat *grio);
int writeA(int fd, char *buf, int buflen);
int readA(int fd, char* buf, int buflen);

void Close(int fd);
void sendErr(int fd, const char *msg, const char *des, const char *err);
int parse(char *uri, char *filepath, char ***args);
void filetype(char *filepath, char *filetype);
int writeHead(int fd, int size, char *type);

#endif