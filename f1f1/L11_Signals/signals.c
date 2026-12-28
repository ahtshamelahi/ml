#include <math.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#define LOOP_COUNT 1000000000
/* ARGSUSED */
static void my_sig_handler(int signo) {
    printf("Handler called for %d\n", signo);
}

int main(void) {
    struct sigaction act;
    sigset_t sig_mask;
    int count = 0;
    double sum = 0;
    double x;

    act.sa_handler = my_sig_handler;   /* set up signal handler */
    act.sa_flags = 0;

    printf("Before handler is installed\n");
    for (int i = 0; i < LOOP_COUNT; ++i) {
        x = (rand() + 0.5) / (RAND_MAX + 1.0);
        sum += sin(x);
    }
    if (sigaction(SIGINT, &act, NULL) == -1) {
        perror("Failed to set SIGINT handler");
        return 1;
    }

    if (sigaction(SIGSEGV, &act, NULL) == -1) {
        perror("Failed to set SIGSEGV handler");
        return 1;
    }
    printf("After handler is installed\n");
    for (int i = 0; i < LOOP_COUNT; ++i) {
        x = (rand() + 0.5) / (RAND_MAX + 1.0);
        sum += sin(x);
    }
    if (sigemptyset(&sig_mask) == -1) {
        perror("Failed to empty signal mask");
        return 1;
    }
    if (sigaddset(&sig_mask, SIGALRM) == -1) {
        perror("Failed to set bit for SIGALRM in mask");
        return 1;
    }
    if (sigprocmask(SIG_BLOCK, &sig_mask, NULL) == -1) {
        perror("Failed to install mask");
        return 1;
    }
    printf("SIGALRM is now blocked\n");
    for (int i = 0; i < LOOP_COUNT; ++i) {
        x = (rand() + 0.5) / (RAND_MAX + 1.0);
        sum += sin(x);
    }
    printf("Going to unblock SIGALRM \n");
    if (sigprocmask(SIG_UNBLOCK, &sig_mask, NULL) == -1) {
        perror("Failed to install mask");
        return 1;
    }
    printf("SIGALRM is now unblocked\n");

    return 0;
}
