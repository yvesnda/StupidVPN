#include <stdio.h>
#include <string.h>
#include <strings.h>
#include "includes/client.h"
#include "includes/server.h"


int strtoint(char *str){
    int result = 0;
    while((*str) != '\0') {
        if(*str > '9' || *str < '0') {
            return -1;
        }
        result = result * 10;
        result = result + (*str - '0');
        str++;
    }
    return result;
}


int main(int argc, char *argv[]){
    
    if(argc != 3) {
        printf("Invalid arguments\nShould be \n--server [PORT]\n or \n[IP_OF_SEVER] [PORT]\n");
        return -1000;
    }

    int isServer = 0;
    char ip[24];

    if(strcmp("--server", argv[1]) == 0) {
        isServer = 1;
    } else {
        strcpy(ip, argv[1]);
    }
    int port = strtoint(argv[2]);

    if(port < 0) {
        printf("Invalid port number");
    }

    if(isServer) {
        printf("Listening on %d\n", port);
        server(port);
    } else {
        printf("Connecting to %s:%d\n", ip, port);
        client(ip, port);
    }

    return 0;
}