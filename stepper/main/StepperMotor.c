#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include <StepperMotor.h>

void stepperSetup(StepperMotor *pStepper)
{
    for(int i = 0; i < 4; i++)
    {
        //pinMode(this->inputPins[i], OUTPUT);
        gpio_reset_pin(pStepper->inputPins[i]);
    	gpio_set_direction(pStepper->inputPins[i], GPIO_MODE_OUTPUT);
    }
}

#define STEPPER_FULLSTEP

void stepperStep(StepperMotor *pStepper, int noOfSteps)
{
	#ifdef STEPPER_FULLSTEP
    bool sequence[][4] = {{true, false, false, true },
                          {false, false, true, true},
                          {false, true, true, false },
                          {true, true, false, false}};
    #else
    bool sequence[][4] = {{1,1,0,0},
                          {1,0,0,0},
                          {1,0,0,1},
                          {0,0,0,1},
                          {0,0,1,1},
                          {0,0,1,0},
                          {0,1,1,0},
                          {0,1,0,0}};
    #endif
    const int sequenceLen = sizeof(sequence) / (4 * sizeof(bool));
    
    int N = abs(noOfSteps);
    int dir = noOfSteps > 0 ? 1 : -1;
    
    int pos = pStepper->position;
    for(int n=0; n<N; n++)
    {
		pos += dir;
		int iSeq = pos % sequenceLen;
		vTaskDelay(pStepper->duration / portTICK_PERIOD_MS);
		for(int j=0; j<4; j++)
			gpio_set_level(pStepper->inputPins[j], sequence[iSeq][j]);
	}
	pStepper->position = pos;
}