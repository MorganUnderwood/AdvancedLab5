/* File: LEDCycle.c
 * Author: Morgan Underwood
 * Date: 2026/02/10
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


int LED, letter;

int input =1;
struct timespec ts;
int delayTime = 125000;  // time for our eyes to see the light.

unsigned char rotateLeftBit(unsigned char v, int n) {
  n %= 3; //number of bits
  return (unsigned char)((v << n) | v >> (3 - n)) & 0x7; //bitshift the desired amount to the left and rotate if it is > 7
}
unsigned char rotateRightBit (unsigned char v, int n) {
  n %=3; //number of bits
  return (unsigned char)(v >> n | (v << (3 - n)) & ((1u<< 3) -1)); //bitshift the desired amount to the right and rotate if it is >0 and equal to 1 if 0
}

void changemode(int);
int kbhit(void);

int main(void) {
  changemode(1); //allow user to input from keyboard

  int i, T1, T2, mode;

while(1){

if(kbhit()){
 letter = getchar();


      if (letter == 0x52 ||letter == 0x72) {  // letter is R/r
        mode = 1;
      }
        
          
           
   
        
      if (letter == 0x4C || letter == 0x6C) {
        mode = 2;
      }
        if (letter == 0x71 || letter == 0x51) {  // letter is Q/q
         mode = 3;
        }
      }
         if (mode == 1) {
        if (!LED) { //start the LED rotation right by going to the furthest left if the LED hasn't been selected
            LED = 2;
          }
          else { //rotate by 2 (it usually would be 1 however this keyboard uses 241 instead of 421)
            LED = rotateRightBit(LED, 2) ;
	  }
  }
 if (mode == 2 ) {  // letter is L/l
        if (!LED) { //start the LED rotation by starting at 1
          LED = 1;
        } else {
          LED = rotateLeftBit(LED, 2);//rotate by 2 (it usually would be 1 however this keyboard uses 241 instead of 421)
        }
      }
      if (mode == 3) {
        ioctl (0, KDSETLED, 0); 
	       	break; //quit
        }
        
      
      clock_gettime(CLOCK_REALTIME, &ts);
      T1 = ts.tv_nsec / 1000000;

      for (i = 1; i < 3; i = i + 1) {
       
        usleep(delayTime);

        clock_gettime(CLOCK_REALTIME, &ts);
        T2 = ts.tv_nsec / 1000000;


        if (T2 < T1) {
          T2 = T2 + 1000;
        }
}

            int keybitson = letter; // turn on the bits equal to user input

            ioctl (1 , KDSETLED, LED); // turn leds equal to user input on
      
    
  }
    changemode(0); //change mode and close program
  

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
