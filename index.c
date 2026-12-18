#include "h.h"

#define MAXBUF 4194304

void cliErr(char *buf, char *full, char *msg, char *des, char *err){
    sendErr(STDOUT_FILENO, msg, des, err);
    free(buf);
    free(full);
    exit(-1);
}

int main(int args, char **argv){
    struct stat fst;
    char *buf, *full, *ptr;
    int fd;

    if((fd = open("cwd/index.html", O_RDONLY, 0)) < 0){ printf("%s\n", strerror(errno)); return -1; }
    if(fstat(fd, &fst)){ return -1; }
    if((buf = malloc(fst.st_size)) == NULL){ return -1; }
    if((full = malloc(MAXBUF)) == NULL){ free(buf); return -1; }

    if(readA(fd, buf, fst.st_size) < 0){ cliErr(buf, full, "Server Error", "Failed to read file", "500"); }
    int i = 0;
    int j = 0;
    int count = 0;
    while(i < fst.st_size){
        if(!strncmp(buf + i, "<!--MARKER-->", 13)){
            if(count == 0){
                char pth[PATH_MAX];
                int usepath = strncmp(argv[0], "index", 5);
                sprintf(pth, "cwd/%s%c", usepath ? argv[0] : "", usepath ? '/' : '\0');
                DIR *dir = opendir(pth);
                if(dir == NULL){ cliErr(buf, full, "Server Error", "Failed to open dir", "500"); }
                
                char *bptr = strrchr(pth, '/');
                struct dirent *etr;
                while((etr = readdir(dir)) != NULL){
                    if(etr->d_name[0] == '.')
                    if(etr->d_name[1] != '.' || !usepath){ continue; }
                    sprintf(bptr, "/%s", etr->d_name);
                    sprintf(
                        full + j,
                        "<ul><li><a href=\"%s\">%s</a></li></ul>",
                        pth + 3, etr->d_name
                    );
                    j += 34 + strlen(pth + 3) + strlen(etr->d_name);
                }        
                if(closedir(dir)){ cliErr(buf, full, "Server Error", "Failed to close dir", "500"); }
            }
            else{ cliErr(buf, full, "Server Error", "Missing implementation for index", "500"); }
            i += 13;
            ++count;
        }
        else{
            full[j] = buf[i];
            ++j; ++i;
        }
    }

    if(writeHead(STDOUT_FILENO, j, "a.html")){ return 1; };
    if(writeA(STDOUT_FILENO, full, j)){ return 1; };
    Close(STDOUT_FILENO);
    return 0;
}