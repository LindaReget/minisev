#include "h.h"

void Close(int fd){
    if(close(fd)){
        int res = errno; 
        printf("Error in close(): %s\n", strerror(res));
        exit(1);
    }
}

void sendErr(int fd, const char *msg, const char *des, const char *err){
    struct stat filestat;
    int errfd = open("cwd/error.html", O_RDONLY);
    if(errfd < 0){ return; }
    if(fstat(errfd, &filestat)){ return; };
    char* buf = malloc(filestat.st_size + MAXLINE);
    char* fbuf = malloc(filestat.st_size + 1);
    if(buf == NULL || fbuf == NULL){ return; }

    if(readA(errfd, fbuf, filestat.st_size + 1) < 0){ return; }
    sprintf(buf, fbuf, msg, err, des);
    sprintf(
        buf,
        "HTTP/1.0 %s %s\r\n"
        "Content-type: text/html\r\n"
        "Content-length: %d\r\n"
        "\r\n",
        err, msg, (int)(strlen(buf))
    );   
    if(writeA(fd, buf, strlen(buf))){ return; };
    sprintf(buf, fbuf, msg, err, des);
    if(writeA(fd, buf, strlen(buf))){ return; };
    
    free(buf);
    free(fbuf);
}

int parse(char *uri, char *filepath, char ***args){
    char root[PATH_MAX];
    char full[PATH_MAX];
    char real[PATH_MAX];
    realpath("./cwd/", root);
    realpath("./cwd/", full);
    size_t rlen = strlen(root);
    
    if(strlen(uri) == 1){ strcpy(uri, "/index"); }
    int i = 0;
    int j = strlen(full);
    while(uri[i] != '\0'){
        if(uri[i] == '?'){ break; }
        else if(uri[i] == '%'){ return -1; }
        else{ full[j] = uri[i]; }
        ++j; ++i;
    }
    full[j] = '\0';

    if(realpath(full, real) == NULL){ return -1; }
    if(strncmp(real, root, rlen) != 0 || (real[rlen] != '/' && real[rlen] != '\0')){ return -1; }

    strcpy(filepath, real);
    char *ptr = strstr(uri, "?");
    char* led = ptr + 1;
    i = 1;
    while(ptr != NULL){
        ++ptr;
        if(*ptr == '\0'){ (*args)[i] = led; ++i; break; }
        else if(*ptr == '&'){ (*args)[i] = led; led = ptr + 1; *ptr = '\0'; ++i; }
    }
    (*args)[0] = strrchr(uri, '/') + 1;
    (*args)[i] = NULL;
    return i;
}

static const struct { const char *ext; const char *type; } mime_table[] = {
    {"html", "text/html"},
    {"htm",  "text/html"},
    {"css",  "text/css"},
    {"js",   "text/javascript"},
    {"mjs",  "text/javascript"},
    {"json", "application/json"},
    {"txt",  "text/plain"},
    {"csv",  "text/csv"},
    {"xml",  "application/xml"},
    {"md",   "text/markdown"},
    {"png",  "image/png"},
    {"jpg",  "image/jpeg"},
    {"jpeg", "image/jpeg"},
    {"gif",  "image/gif"},
    {"webp", "image/webp"},
    {"svg",  "image/svg+xml"},
    {"ico",  "image/x-icon"},
    {"mp3",  "audio/mpeg"},
    {"wav",  "audio/wav"},
    {"mp4",  "video/mp4"},
    {"webm", "video/webm"},
    {"woff",  "font/woff"},
    {"woff2", "font/woff2"},
    {"ttf",   "font/ttf"},
    {"pdf",  "application/pdf"},
    {"zip",  "application/zip"},
    {"gz",   "application/gzip"},
    {"wasm", "application/wasm"},
};

void filetype(char *filepath, char *filetype){
    const char *slash = strrchr(filepath, '/');
    const char *name  = slash ? slash + 1 : filepath;
    const char *dot   = strrchr(name, '.');

    if(dot && dot != name && dot[1] != '\0'){
        for(size_t i = 0; i < sizeof mime_table / sizeof mime_table[0]; ++i){
            if(strcasecmp(dot + 1, mime_table[i].ext) == 0){
                strcpy(filetype, mime_table[i].type);
                return;
            }
        }
    }
    strcpy(filetype, "application/octet-stream");
}

int writeHead(int fd, int size, char *type){
    char buf[MAXLINE];
    char file[128];
    filetype(type, file);
    sprintf(
        buf,
        "HTTP/1.0 200 OK\r\n"
        "Server: minisev\r\n"
        "Connection: close\r\n"
        "Content-length: %d\r\n"
        "Content-type: %s\r\n"
        "\r\n",
        size, file
    );
    if(writeA(fd, buf, strlen(buf))){ return -1; };
    return 0; 
}