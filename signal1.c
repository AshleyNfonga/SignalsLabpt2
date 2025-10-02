#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t sig_received = 0; // global variable to track signal

void handler(int signum) {
    printf("Hello World!\n");
    sig_received = 1; // mark signal as received
}

int main() {
    signal(SIGALRM, handler); // register handler
    alarm(5); // schedule SIGALRM in 5 seconds

    while (!sig_received) {
        pause(); // wait for signal
    }

    printf("Turing was right!\n"); // extra print in main
    return 0;
}
