// P12 - PROGRAM TIMING //
// DEMONSTRATION OF TIMING OPERATIONS //
#include <stdio.h>
#include <time.h>
#include <unistd.h>
int delayTime = 125000; //time for our eyes to see the light.
int main(void) {
    int i, T1, T2;
    struct timespec ts;

    // Get initial time
    clock_gettime(CLOCK_REALTIME, &ts);
    T1 = ts.tv_nsec / 1000000;

    for (i = 1; i < 3; i = i + 1) {
        // Pause execution so the time actually changes
        // usleep uses microseconds (1,000,000 = 1 second)
        usleep(delayTime); // 

        clock_gettime(CLOCK_REALTIME, &ts);
        T2 = ts.tv_nsec / 1000000;

        // ACCOUNT FOR T2 ROLL OVER 
        // (If the clock crossed into a new second, T2 will be smaller than T1)
        if (T2 < T1) {
            T2 = T2 + 1000;
        }

        printf("Iteration %d - Thousandths of a second elapsed: %d\n", i, T2 - T1);
    }

    return 0;
}