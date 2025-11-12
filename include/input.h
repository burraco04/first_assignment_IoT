#ifndef __INPUT__
#define __INPUT__

void initInput();
void turnOffInterrupts();
int getLastButtonPressed();
void resetInput();
bool isButtonPressed(int buttonIndex);
void buttonHandler(int i);
bool correctButtonCheck(int i, int j, int* array);
 
#endif
