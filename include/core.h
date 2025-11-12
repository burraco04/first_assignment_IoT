#ifndef __CORE__
#define __CORE__

#define INTERRUPT_PIN 2
#define RED_LED_PIN 3
#define INTRO_STATE 1
#define SLEEPING_STATE 2
#define STAGE1_STATE 3
#define GAME_STATE 4 
#define INBETWEEN_ROUNDS_STATE 5 
#define FINAL_STATE 6

/* core business logic  */
void shuffleArray(int *array, int n);
void initCore();
void intro();
void sleeping();
void stage1();
void play();
void shortPause();
void finalize();

#endif
