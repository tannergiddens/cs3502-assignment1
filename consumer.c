#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

volatile sig_atomic_t shutdown_flag = 0;
volatile sig_atomic_t stats_flag = 0;

void handle_sigint(int sig) {
    shutdown_flag = 1;
}

void handle_sigusr1(int sig) {
    stats_flag = 1;
}

int main(int argc, char *argv[]) {
    struct sigaction sa_int, sa_usr;
    char line[4096];
    long total_bytes = 0;
    int total_lines = 0;
    int verbose = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-v") == 0) {
            verbose = 1;
        }
    }

    sa_int.sa_handler = handle_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;
    sigaction(SIGINT, &sa_int, NULL);

    sa_usr.sa_handler = handle_sigusr1;
    sigemptyset(&sa_usr.sa_mask);
    sa_usr.sa_flags = 0;
    sigaction(SIGUSR1, &sa_usr, NULL);

    while (!shutdown_flag && fgets(line, sizeof(line), stdin) != NULL) {
        total_lines++;
        total_bytes += strlen(line);

        if (verbose) {
            printf("%s", line);
            fflush(stdout);
        }

        if (stats_flag) {
            printf("[SIGUSR1] Lines processed: %d, Bytes processed: %ld\n", total_lines, total_bytes);
            fflush(stdout);
            stats_flag = 0;
        }

	usleep(1000);
    }

    printf("Consumer exiting. Total lines: %d, Total bytes: %ld\n", total_lines, total_bytes);

    return 0;
}
