#include "h.h"

void cliErr(int clifd, const char *msg, const char *des, const char *err, struct Riostat *grio){
    sendErr(clifd, msg, des, err);
    Close(clifd);
    rio_free(grio);
}

void chldHandler(int sig){
    int serrno = errno;
    while(waitpid(-1, NULL, WNOHANG) > 0);
    errno = serrno;
}

int main(int argc, char** argv){ // Child SIG handler
    if(argc != 2){ printf("Missing port arg\n"); return 1; }
    struct sigaction sac;
    memset(&sac, 0, sizeof(sac));
    sac.sa_handler = chldHandler;
    sac.sa_flags = SA_RESTART | SA_SIGINFO;
    if(sigaction(SIGCHLD, &sac, NULL)){ printf("Error in sigaction\n"); return 1; }

    struct addrinfo hints, *list, *temp;
    struct sockaddr addr;
    struct stat filestat;
    socklen_t len = sizeof(addr);
    char buf[MAXLINE];
    char pth[MAXLINE];
    char ver[MAXLINE];
    char uri[MAXLINE];
    char met[MAXLINE];
    char host[256];
    char serv[256];
    char file[256];
    char **args;
    int optval = 1;
    int res, fd, clifd;

    memset(&hints, 0, sizeof(hints));
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE | AI_ADDRCONFIG | AI_NUMERICSERV;
    res = getaddrinfo(NULL, argv[1], &hints, &list);
    if(res){ printf("%s\n", gai_strerror(res)); return 1; }
    
    for(temp = list; temp != NULL; temp = temp->ai_next){
        if((fd = socket(temp->ai_family, temp->ai_socktype, temp->ai_protocol)) < 0){ continue; }
        if(setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, (void *)(&optval), sizeof(int))){ Close(fd); continue; }
        if(bind(fd, temp->ai_addr, temp->ai_addrlen)){ Close(fd); continue; }
        break;
    }
    if(temp == NULL){ printf("Unsuccessful\n"); return 1; }
    if(listen(fd, 1024)){ printf("Listen failed\n"); return 1; }
    freeaddrinfo(list);

    while(1){
        if((clifd = accept(fd, &addr, &len)) < 0){ continue; }
        res = getnameinfo(&addr, len, host, sizeof(host), serv, sizeof(serv), NI_NUMERICHOST | NI_NUMERICSERV);
        if(res){ printf("%s\n", gai_strerror(res)); Close(fd); continue; }
        printf("IP: %s PORT: %s\n", host, serv);

        struct Riostat grio;
        rio_init(&grio, clifd);
        rio_readline(&grio, buf);
        res = sscanf(buf, "%s %s %s", met, uri, ver);
        while(rio_readline(&grio, buf)){
            if(buf[0] == '\n' || buf[0] == '\r'){ break; }
        }
        
        if(res != 3){
            cliErr(clifd, "Bad Request", "Malformed request header", "400", &grio);
            continue;
        }
        else if(strcasecmp("GET", met)){ 
            cliErr(clifd, "Bad Request", "Only HTTP GET requests", "400", &grio);
            continue; 
        }
        args = malloc(sizeof(void *) * 64);
        argc = parse(uri, pth, &args);
        if(argc == -1){
            cliErr(clifd, "Bad Request", "Uri tag is invalid", "400", &grio);
            continue;
        }

        if(stat(pth, &filestat)){
            cliErr(clifd, "Server Error", "Filed to check file", "500", &grio);
            continue;
        };
        if(S_ISDIR(filestat.st_mode)){
            res = fork();
            if(res == 0){
                Close(fd);
                if(dup2(clifd, STDOUT_FILENO) < 0){ cliErr(clifd, "Server Error", "Pipe dup2 failure", "500", &grio); exit(1); }
                execv("cwd/index", args);
                cliErr(clifd, "Server Error", strerror(errno), "500", &grio);
                exit(1);
            }
            else if(res < 0){
                cliErr(clifd, "Server Error", "Failed to fork", "500", &grio);
                continue;
            }
        }
        else if(filestat.st_mode & S_IXUSR){
            res = fork();
            if(res == 0){
                Close(fd);
                if(dup2(clifd, STDOUT_FILENO) < 0){ cliErr(clifd, "Server Error", "Pipe dup2 failure", "500", &grio); exit(1); }
                execv(pth, args);
                cliErr(clifd, "Server Error", "Failed to exec", "500", &grio);
                exit(1);
            }
            else if(res < 0){
                cliErr(clifd, "Server Error", "Failed to fork", "500", &grio);
                continue;
            }
        }
        else{
            if(writeHead(clifd, (int)(filestat.st_size), pth)){ Close(clifd); rio_free(&grio); continue; };
            
            if((res = open(pth, O_RDONLY, 0)) < 0){ Close(clifd); rio_free(&grio); continue; }
            char* mptr = mmap(0, filestat.st_size, PROT_READ, MAP_PRIVATE, res, 0);
            if(mptr == MAP_FAILED){ Close(clifd); Close(res); rio_free(&grio); continue; }
            if(writeA(clifd, mptr, filestat.st_size)){ Close(clifd); rio_free(&grio); continue; };

            Close(res);
            if(munmap(mptr, filestat.st_size)){ Close(clifd); rio_free(&grio); continue; };
        }
        Close(clifd);
        rio_free(&grio);
    }
}

// <html>
//     <title>Error</title>
//     <body style="background-color: #202020; margin: 0; color: #ffffff; text-align: center;">
//         <h1>%s</h1>
//         <p>%s</p>
//     </body>