/* File: LEDCycle.c
 * Author: Morgan Underwood
 * Date: 2026/02/24
 * Description: Bit shifts the LEDs on a keyboard left 
 * depending on user inputs
*/

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <linux/kd.h> //KDSETLED
int LED =1;

unsigned char rotateLeftBit (unsigned char v, int n) {
	n%=3;
	return (unsigned char)((v <<n ) | v >>(3-n)) &0x7;
}
	
	
	
}




void changemode (int);
int kbhit (void);
	


int main (void){
	changemode(1);
	int letter; 
	while (1) {
		if (kbhit()){
			letter = getchar();
			printf ("\nGot %c\n", letter);
			if (letter == 0x52 || letter == 0x72) { //letter is R/r 
				printf("%u\n", LED);
				if (LED == 2) {
				 LED >> 1 ;
				
			
			if (LED == 1) {
				LED >> 2;
			}
			if (LED == 4) {
				LED >> 1;
			}
		}
				
				
					
				
			}
			if (letter == 0x4C || letter == 0x6C) { //letter is L/l
			 LED = rotateLeftBit (LED,2);
		}
			
			if (letter == 0x71 || letter == 0x51 )  { //letter is Q/q
				break;
			}
			
			
			
		}
		
	}
	changemode(0);
}

void changemode (int dir) {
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

int kbhit (void) {
	struct timeval tv;
	fd_set rdfs;
	tv.tv_sec = 0;
	FD_ZERO (&rdfs);
	FD_SET (STDIN_FILENO, &rdfs);
	select (STDIN_FILENO + 1, &rdfs, NULL, NULL, &tv);
	return FD_ISSET(STDIN_FILENO, &rdfs);
}
			
	
	




