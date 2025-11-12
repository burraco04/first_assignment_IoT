#include "core.h"
#include "Arduino.h"
#include "kernel.h"
#include "input.h"
#include "config.h"
#include <LiquidCrystal_I2C.h>
#include <avr/sleep.h>

#define MAX_TIME_IN_INTRO_STATE 5000
#define MAX_TIME_IN_STAGE1_STATE 2500
#define MAX_TIME_IN_GAME_STATE 20000
#define MAX_TIME_IN_FINAL_STATE 5000
#define MAX_TIME_IN_INBETWEEN_ROUNDS_STATE 2500

/* core business logic */
LiquidCrystal_I2C lcd = LiquidCrystal_I2C(0x27, 20, 4);
int currIntensity = 0;
int fadeAmount = 1;
int sequence[4] = {0, 1, 2, 3};
int currPosition = 0; // used to notify how many buttons have been pressed in the current level
int score = 0;
int deficit = 2500; 
int coefficient = 0;

void initCore(){
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  pinMode(INTERRUPT_PIN, INPUT);
  pinMode(RED_LED_PIN, OUTPUT);
}

void intro(){
  if (isJustEnteredInState()){
    resetStateTime();
    resetInput();
    lcd.clear();
    lcd.setCursor(2, 1);
    lcd.print("Welcome to TOS!");
    lcd.setCursor(2, 2);
    lcd.print("Press B1 to Start");
  }
  analogWrite(RED_LED_PIN, currIntensity);
  currIntensity = currIntensity + fadeAmount;  
  if (currIntensity == 0 || currIntensity == 255) {
        fadeAmount = -fadeAmount ;   
      }
  if (isButtonPressed(0)){
    changeState(STAGE1_STATE);
  }    
  if (getCurrentTimeInState() > MAX_TIME_IN_INTRO_STATE){
    changeState(SLEEPING_STATE);
  }
}



void sleeping()
{
  analogWrite(RED_LED_PIN, 0);
  lcd.clear();
  lcd.noBacklight();
  currIntensity = 0;  
  analogWrite(RED_LED_PIN, currIntensity);
  turnOffInterrupts();
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);    
  sleep_enable();  
  sleep_mode();
  //riparte da qui quando viene risvegliato
  initInput();
  lcd.backlight();
  changeState(INTRO_STATE);
}

void stage1(){
  if (isJustEnteredInState()){
    resetInput();
    analogWrite(RED_LED_PIN, 0);
    resetStateTime();
    lcd.clear();
    lcd.print("Go!");
  } 
  int dt = getCurrentTimeInState();
  coefficient = analogRead(POT_PIN);
  Serial.println(coefficient);
  coefficient = map(coefficient, 0, 1024, 0, deficit);
  if (dt > MAX_TIME_IN_INTRO_STATE){
    changeState(GAME_STATE);
  }
}

void play(){
  if (isJustEnteredInState()){
    resetInput();
    resetStateTime();
    lcd.clear();
    shuffleArray(sequence, NUM_BUTTONS);
    for (int i = 0; i < 4; i++){
      lcd.print(sequence[i]+1);
      lcd.print(" ");
    }
  }

  if (isButtonPressed(sequence[currPosition])){
    currPosition++;
  }

  if(!correctButtonCheck(currPosition, getLastButtonPressed(), sequence)){
    changeState(FINAL_STATE);
  }
  
  if (currPosition == 4){
    resetSequenceMade();
    currPosition = 0;
    score++;
    resetInput();
    changeState(INBETWEEN_ROUNDS_STATE);
  }
  /* change the state if max time elapsed*/
  if (getCurrentTimeInState() > MAX_TIME_IN_GAME_STATE-score*coefficient){
    changeState(FINAL_STATE);          
  }
}

void shortPause(){
  if (isJustEnteredInState()){
    resetStateTime();
    lcd.clear();
    lcd.print("GOOD! Score: ");
    lcd.print(score);
  }
  
  if (getCurrentTimeInState() > MAX_TIME_IN_INBETWEEN_ROUNDS_STATE){
    changeState(GAME_STATE);          
  }
}

void finalize()
{
    if (isJustEnteredInState())
    {
      resetStateTime();
      resetInput();
      currPosition = 0;
      lcd.clear();
      lcd.print("Game Over");
      lcd.setCursor(0,1);
      lcd.print("Final score: ");
      lcd.print(score);
      score = 0;
    }
    
    if(getCurrentTimeInState() > MAX_TIME_IN_FINAL_STATE){
      changeState(INTRO_STATE);
    }
    
}
