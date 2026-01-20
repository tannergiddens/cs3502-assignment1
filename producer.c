#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <getopt.h>
#include <signal.h>

volatile sig_atomic_t shutdown_flag = 0;

void handle_sigint(int sig) {
    shutdown_flag = 1;
}

int main(int argc, char *argv[]) {
    char *filename = NULL;
    int buffer_size = 4096;
    int opt;

    while ((opt = getopt(argc, argv, "f:b:")) != -1) {
        switch (opt) {
            case 'f':
                filename = optarg;
                break;
            case 'b':
                buffer_size = atoi(optarg);
                if (buffer_size <= 0) {
                    fprintf(stderr, "Invalid buffer size\n");
                    return 1;
                }
                break;
            default:
                fprintf(stderr, "Usage: %s [-f file] [-b buffer_size]\n", argv[0]);
                return 1;
        }
    }

    struct sigaction sa;
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);

    FILE *infile = stdin;
    if (filename != NULL) {
        infile = fopen(filename, "r");
        if (!infile) {
            perror("Error opening file");
            return 1;
        }
    }

    char *buffer = malloc(buffer_size);
    if (!buffer) {
        perror("malloc failed");
        if (infile != stdin) fclose(infile);
        return 1;
    }

    size_t bytes;
    while (!shutdown_flag && (bytes = fread(buffer, 1, buffer_size, infile)) > 0) {
        size_t written = fwrite(buffer, 1, bytes, stdout);
        fflush(stdout);

    }

    if (infile != stdin) fclose(infile);
    free(buffer);

    fprintf(stderr, "Producer exiting gracefully.\n");
    return 0;
}
