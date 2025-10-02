#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

volatile sig_atomic_t sig_received = 0; // tracks SIGALRM
time_t start_time;                      // program start time

// SIGALRM handler: print message every second
void alarm_handler(int signum) {
    printf("Hello World!\n");
    sig_received = 1;
    alarm(1); // schedule next SIGALRM in 1 second
}

// SIGINT handler: triggered on Ctrl+C
void sigint_handler(int signum) {
    time_t end_time = time(NULL);
    printf("\nProgram ran for %ld seconds.\n", end_time - start_time);
    exit(0);
}

int main() {
    start_time = time(NULL);          // record start time
    signal(SIGALRM, alarm_handler);   // register SIGALRM handler
    signal(SIGINT, sigint_handler);   // register Ctrl+C handler

    alarm(1); // first alarm in 1 second

    while (1) {            // infinite loop
        pause();           // wait for signals
        if (sig_received) {
            printf("Turing was right!\n");
            sig_received = 0; // reset for next alarm
        }
    }

    return 0;
}
