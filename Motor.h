
#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

enum Direction {
   RIGHT = HIGH,
   LEFT = LOW
};

class Motor {
private:
   int Steps_per_revolution;
   int _STEP;
   int _DIR;
   int _ENA;

public:
   Motor(int pin1, int pin2, int enablePin);

   void define_motor();
   void motor_start(Direction direction, int steps);
   void motor_stop();
   int get_step_per_revolution();
};

class Encoder {
private:
   Motor* _mymotor;
   int _CLK;
   int _DIT;

public:
   Encoder(Motor* mymotor, int pin1, int pin2);

   void define_encoder();
   void rotate_motor(Direction direction, float degrees);
   void stop_motor();
};

#endif
