#ifndef __KERNEL__
#define __KERNEL__

#include "Arduino.h" 

#define DEBUG

/* general state management procedure */

void initKernel();
void updateStateTime();
void changeState(int new_state);
void resetStateTime();

int getCurrentState();
long getCurrentTimeInState();
long getEnteredStateTime();
bool isJustEnteredInState();
void shuffleArray(int *array, int n);
bool isSequenceMade();
void resetSequenceMade();
/* for debugging */
void logMsg(const String& msg);
 

#endif
