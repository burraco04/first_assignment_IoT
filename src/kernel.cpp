#include "kernel.h" 
#include "config.h"

/* current state */
int currentState;

/* time in which the game entered in current state */
long enteredStateTime;

/* how long it the game is in current state */
long currentTimeInState;

/* flag which is true if it is the first cycle in that state */
bool firstCheckInState; 

/* true if the sequence has already been generated */
bool sequenceMade;

/* state management procedures */

void initKernel(){
  currentState = INTRO_STATE;
  enteredStateTime = millis();
  sequenceMade = false;
  firstCheckInState = true;
}

int getCurrentState(){
  return currentState;
}

long getCurrentTimeInState(){
  return currentTimeInState;
}

long getEnteredStateTime(){
  return enteredStateTime;
}

bool isJustEnteredInState(){
  bool com = firstCheckInState;
  firstCheckInState = false;
  return com;
}

void shuffleArray(int *array, int n) {
  if(!isSequenceMade()){
    for (int i = n - 1; i > 0; i--) {
      int j = random(0, i + 1);
      int temp = array[i];
      array[i] = array[j];
      array[j] = temp;
    }
    sequenceMade = true;
  }
  
}

bool isSequenceMade(){
    return sequenceMade;
}

void resetSequenceMade(){
  sequenceMade = false;
}

void changeState(int new_state){
  currentState = new_state;
  enteredStateTime = millis();
  firstCheckInState = true;
}

void resetStateTime(){ 
  enteredStateTime = millis();
}

void updateStateTime(){
    currentTimeInState = millis() - enteredStateTime;
}

void logMsg(const String& msg){
  #ifdef __DEBUG__
  Serial.println(msg);
  #endif
}

