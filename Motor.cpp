
#include "Motor.h"

Motor::Motor(int pin1, int pin2, int enablePin) {
   _STEP = pin1;
   _DIR = pin2;
   _ENA = enablePin;
}

void Motor::define_motor() {
   Steps_per_revolution = 200;

   pinMode(_DIR, OUTPUT);
   pinMode(_STEP, OUTPUT);
   pinMode(_ENA, OUTPUT);

   digitalWrite(_ENA, LOW);
   digitalWrite(_STEP, LOW);
}

void Motor::motor_start(Direction direction, int steps) {

   digitalWrite(_ENA, LOW);

   if (direction == LEFT) {
      digitalWrite(_DIR, HIGH);
   } 
   else if (direction == RIGHT) {
      digitalWrite(_DIR, LOW);
   } 
   else {
      return;
   }

   for (int i = 0; i < steps; i++) {
      digitalWrite(_STEP, HIGH);
      delayMicroseconds(500);

      digitalWrite(_STEP, LOW);
      delayMicroseconds(500);
   }

   if (direction == RIGHT) {
      Serial.println("Motor spins right");
   } 
   else {
      Serial.println("Motor spins left");
   }
}

void Motor::motor_stop() {
   digitalWrite(_STEP, LOW); 
   digitalWrite(_ENA, HIGH);

   Serial.println("Motor disabled");
}

int Motor::get_step_per_revolution() {
   return Steps_per_revolution;
}

Encoder::Encoder(Motor* mymotor, int pin1, int pin2) {
   _mymotor = mymotor;
   _CLK = pin1;
   _DIT = pin2;
}

void Encoder::define_encoder() {
   pinMode(_CLK, INPUT_PULLUP);
   pinMode(_DIT, INPUT_PULLUP);
}

void Encoder::rotate_motor(Direction direction, float degrees) {
   int steps = (degrees / 360.0) * _mymotor->get_step_per_revolution();

   _mymotor->motor_start(direction, steps);
}

void Encoder::stop_motor() {
   _mymotor->motor_stop();
}
