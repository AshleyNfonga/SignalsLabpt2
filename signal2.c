#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t sig_received = 0; // global variable to track signal

void handler(int signum) {
    printf("Hello World!\n");
    sig_received = 1;        // mark signal as received
    alarm(5);                // schedule next SIGALRM in 5 seconds
}

int main() {
    signal(SIGALRM, handler); // register handler
    alarm(5);                 // first alarm in 5 seconds

    while (1) {               // infinite loop
        pause();              // wait for signal
        if (sig_received) {
            printf("Turing was right!\n"); // extra print in main
            sig_received = 0;              // reset for next alarm
        }
    }

    return 0;
}
