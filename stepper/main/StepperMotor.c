#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include <StepperMotor.h>

void stepperSetup(StepperMotorConfig *pConfig)
{
    for(int i = 0; i < 4; i++)
    {
        //pinMode(this->inputPins[i], OUTPUT);
        gpio_reset_pin(pConfig->inputPins[i]);
    	gpio_set_direction(pConfig->inputPins[i], GPIO_MODE_OUTPUT);
    }
}

void stepperStep(StepperMotorConfig *pConfig, int noOfSteps)
{
    //    The following 2D array represents the sequence that must be
    //    used to acheive rotation. The rows correspond to each step, and
    //    the columns correspond to each input. L
    bool sequence[][4] = {{false, false, false, true },
                          {false, false, true, true},
                          {false, false, true, false },
                          {false, true, true, false},
                          {false, true, false, false },
                          {true, true, false, false},
                          {true, false, false, false },
                          {true, false, false, true}};
                     
    int factor = abs(noOfSteps) / noOfSteps;    // If noOfSteps is +, factor = 1. If noOfSteps is -, factor = -1
    noOfSteps = abs(noOfSteps);    // If noOfSteps was in fact negative, make positive for future operations

    //    The following algorithm runs through the sequence the specified number
    //    of times
    for(int sequenceNum = 0;  sequenceNum <= noOfSteps/8; sequenceNum++)
    {
        for(int position = 0; ( position < 8 ) && ( position < ( noOfSteps - sequenceNum*8 )); position++)
        {
			int j = (int)(3.5 - (3.5*factor) + (factor*position));
            //delay(duration);
            vTaskDelay(pConfig->duration / portTICK_PERIOD_MS);
            for(int i = 0; i < 4; i++)
            {
                //digitalWrite(this->inputPins[i], sequence[(int)(3.5 - (3.5*factor) + (factor*position))][i]);
                gpio_set_level(pConfig->inputPins[i], !sequence[j][i]);
            }
        }
    }
}