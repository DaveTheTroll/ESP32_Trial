#pragma once

typedef struct _StepperMotor
{
    int inputPins[4];    // The input pin numbers
    int duration;    // Step duration in ms
    int position;
} StepperMotor;


void stepperSetup(StepperMotor *pStepper);
void stepperStep(StepperMotor *pStepper, int noOfSteps);