/* httpd.c - a small hypertext server */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main(void)
{
    int listener; /* file descriptor for the listening socket */
    struct sockaddr_in addr; /* the address we will answer on */

    /*
     * Ask the kernel for a network endpoint.
     * AF_INET means IPv4, SOCK_STREAM means TCP.
     * We get back a file descriptor, an int that
     * Unix lets us treat like an open file.
     */

    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) {
        perror("socket");
        exit(1);
    }

    /*
     * Attach the socket to an address and port.
     * INADDR_LOOPBACK is 127.0.0.1, so only this machine can reach us.
     * htons and htonl put numbers in network byte order, because
     * machines disagree about which byte of a number comes first.
     */
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(listener, (struct sockaddr *)&addr, sizeof addr) < 0) {
        perror("bind");
        exit(1);
    }
    printf("httpd: bound to port %d\n", PORT);

    close(listener);
    return 0;
}

