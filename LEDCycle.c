/* File: LEDCycle.c
 * Author: Morgan Underwood
 * Date: 2026/02/24
 * Description: Bit shifts the LEDs on a keyboard left
 * depending on user inputs
 */

#include <linux/kd.h>  //KDSETLED
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>

int LED;
struct timespec ts;
int delayTime = 125000;  // time for our eyes to see the light.

unsigned char rotateLeftBit(unsigned char v, int n) {
  n %= 3;
  return (unsigned char)((v << n) | v >> (3 - n)) & 0x7;
}

void changemode(int);
int kbhit(void);

int main(void) {
  changemode(1);

  int letter, i, T1, T2;
  while (1) {
    if (kbhit()) {
      letter = getchar();
      if (letter == 0x52 || letter == 0x72) {  // letter is R/r
        if (!LED) {
          LED = 2;
        } else {
          if (LED == 2) {
            LED >> 1;

            if (LED == 1) {
              LED >> 2;
            }
            if (LED == 4) {
              LED >> 1;
            }
          }
        }
      }
      if (letter == 0x4C || letter == 0x6C) {  // letter is L/l
        if (!LED) {
          LED = 1;
        } else {
          LED = rotateLeftBit(LED, 2);
        }
      }
      clock_gettime(CLOCK_REALTIME, &ts);
      T1 = ts.tv_nsec / 1000000;

      for (i = 1; i < 3; i = i + 1) {
        // Pause execution so the time actually changes
        // usleep uses microseconds (1,000,000 = 1 second)
        usleep(delayTime);  //

        clock_gettime(CLOCK_REALTIME, &ts);
        T2 = ts.tv_nsec / 1000000;

        // ACCOUNT FOR T2 ROLL OVER
        // (If the clock crossed into a new second, T2 will be smaller than T1)
        if (T2 < T1) {
          T2 = T2 + 1000;
        }

        printf("Iteration %d - Thousandths of a second elapsed: %d\n", i,
               T2 - T1);

        if (letter == 0x71 || letter == 0x51) {  // letter is Q/q
          break;
        }
      }
    }
    changemode(0);
  }

  void changemode(int dir) {
    static struct termios oldt, newt;
    if (dir == 1) {
      tcgetattr(STDIN_FILENO, &oldt);
      newt = oldt;
      newt.c_lflag &= ~(ICANON | ECHO);
      tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    } else {
      tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    }
  }

  int kbhit(void) {
    struct timeval tv;
    fd_set rdfs;
    tv.tv_sec = 0;
    FD_ZERO(&rdfs);
    FD_SET(STDIN_FILENO, &rdfs);
    select(STDIN_FILENO + 1, &rdfs, NULL, NULL, &tv);
    return FD_ISSET(STDIN_FILENO, &rdfs);
  }
