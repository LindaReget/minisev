#include "h.h"

// Simple echo first arg

int main(int argc, char** argv){
    if(argc < 2){
        char *title = "A echo client for HTTP requests\n\n";
        char *des = "Must have at least 1 argument, specific by placing\n"
                    "a ? at the end of the url followed by the one or  \n"
                    "more arguments, each seperated by a &.            \n";
        if(writeHead(STDOUT_FILENO, strlen(title) + strlen(des), "a.txt")){ return 1; }
        printf("%s%s", title, des);
        return 0;
    }
    
    int i = 1;
    int size = 0;
    while(argv[i] != NULL){ size += strlen(argv[i]) + 1; ++i; }
    if(writeHead(STDOUT_FILENO, size, "a.txt")){ return 1; }

    i = 1;
    while(argv[i] != NULL){ printf("%s\n", argv[i]); ++i; }
    return 0;
}