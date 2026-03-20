#pragma once

typedef struct _StepperMotorConfig
{
    int inputPins[4];    // The input pin numbers
    int duration;    // Step duration in ms
} StepperMotorConfig;


void stepperSetup(StepperMotorConfig *pConfig);
void stepperStep(StepperMotorConfig *pConfig, int noOfSteps);    // Step a certain number of steps. + for one way and - for the other