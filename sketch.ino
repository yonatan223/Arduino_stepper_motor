
#include "Motor.h"

Motor mymotor(6, 7, 5);
Encoder myencoder(&mymotor, 2, 3);

void setup() {
   Serial.begin(9600);

   mymotor.define_motor();
   myencoder.define_encoder();
}

void loop() {
   myencoder.rotate_motor(RIGHT, 180);

   delay(3000);

   myencoder.rotate_motor(LEFT, 90);

   delay(3000);

   myencoder.stop_motor();

   delay(3000);
}
