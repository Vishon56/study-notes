#ifndef __ENCODER_H
#define __ENCODER_H

#include <stdint.h>

void EncoderSensorInit(void);
void EXTI0_IRQHandler(void);
void EXTI1_IRQHandler(void);
int16_t EncoderSensor_Get(void);

#endif
