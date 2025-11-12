#include "kernel.h"
#include "input.h"
#include "Arduino.h"
#include "config.h"
#define EI_NOTINT0    // skip INT0 (digital pin 2)
#define EI_NOTINT1    // skip INT1 (digital pin 3)
#include <EnableInterrupt.h>

#define BOUNCING_TIME 50

// #define __DEBUG__


uint8_t inputPins[NUM_BUTTONS] = {BUT01_PIN, BUT02_PIN, BUT03_PIN, BUT04_PIN};
uint8_t ledPins[NUM_BUTTONS] = {LED_1_PIN, LED_2_PIN, LED_3_PIN, LED_4_PIN};
bool buttonPressed[NUM_BUTTONS] = {false, false, false, false};
bool firstMoveMade = false;

/* used for debouncing */
long lastButtonPressedTimestamps[NUM_BUTTONS];

void buttonHandler(int i);
void buttonHandler0(){ buttonHandler(0); }
void buttonHandler1(){ buttonHandler(1); }
void buttonHandler2(){ buttonHandler(2); }
void buttonHandler3(){ buttonHandler(3); }

void (*buttonHandlers[NUM_BUTTONS])() = { buttonHandler0, buttonHandler1,buttonHandler2, buttonHandler3};

void buttonHandler(int i){
  long ts = millis();
  if (ts - lastButtonPressedTimestamps[i] > BOUNCING_TIME){
    lastButtonPressedTimestamps[i] = ts;
    int status = digitalRead(inputPins[i]);
    
    if (status == HIGH && !buttonPressed[i]) { 
        buttonPressed[i] = true;
      	digitalWrite(ledPins[i], HIGH);
        if(getCurrentState()==GAME_STATE){
          firstMoveMade = true;
        }

    }
  }
}

bool correctButtonCheck(int i, int j, int *array){
  if(firstMoveMade){
    return array[i-1]==j;
  } else{
    return true;
  }
}

void wakeUp(){

}

void initInput(){
  for (int i = 0; i < NUM_BUTTONS; i++) {
    pinMode(inputPins[i], INPUT);  
    pinMode(ledPins[i], OUTPUT);
    enableInterrupt(inputPins[i], buttonHandlers[i], RISING);       
  }
  enableInterrupt(INTERRUPT_PIN, wakeUp, RISING);
}
void turnOffInterrupts(){
  for (int i = 1; i < NUM_BUTTONS; i++) {
    disableInterrupt(inputPins[i]);       
  }
}
int getLastButtonPressed(){
    int last = 0;
    for(int i = 1; i < NUM_BUTTONS; i++){
      if(lastButtonPressedTimestamps[i]>lastButtonPressedTimestamps[last]){
        last = i;
      }
    }
    return last;
}
void resetInput()
{
    long ts = millis();
    for (int i = 0; i < NUM_BUTTONS; i++)
    {
        buttonPressed[i] = false;
        digitalWrite(ledPins[i], LOW);
        lastButtonPressedTimestamps[i] = ts;
    }
    firstMoveMade = false;
}
bool isButtonPressed(int buttonIndex){
  return buttonPressed[buttonIndex];
}





