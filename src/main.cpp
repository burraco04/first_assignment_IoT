#include "kernel.h"
#include "config.h"
#include "core.h"
#include "input.h" 

void setup() {
  Serial.begin(9600);
  initCore();
  initInput();
  initKernel();
  randomSeed(analogRead(0));
}

void loop(){ 
  updateStateTime();
  switch (getCurrentState()) { 
  case INTRO_STATE:
    intro();
    break;
  case SLEEPING_STATE:
    sleeping();
    break;
  case STAGE1_STATE:
    stage1();
    break;
  case GAME_STATE:
    play();
    break;
  case INBETWEEN_ROUNDS_STATE:
    shortPause();
    break;
  case FINAL_STATE:
    finalize();
    break;
  }
}
