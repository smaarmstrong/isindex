/* httpd.c - a small hypertext server */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>

int main(void)
{
    int listener; /* file descriptor for the listening socket */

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
    printf("httpd: got socket %d\n", listener);

    close(listener);
    return 0;
}

