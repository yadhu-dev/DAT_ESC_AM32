#include <Servo.h>

Servo esc;

float dutyCycle = 7.5;   // Default stop position

void setup() {
  Serial.begin(115200);

  esc.attach(9);

  // Hold stop position for 10 seconds
  esc.writeMicroseconds(1500);
  delay(20000);

  Serial.println("Enter duty cycle (5.0 to 10.0):");
}

void loop() {

  // Check for new duty cycle from user
  if (Serial.available()) {

    float newDuty = Serial.parseFloat();

    if (newDuty >= 5.0 && newDuty <= 10.0) {

      dutyCycle = newDuty;

      // Convert duty cycle % to pulse width
      int pulseWidth = (int)(dutyCycle * 200.0);
      // 5.0% -> 1000us
      // 7.5% -> 1500us
      // 10.0% -> 2000us

      esc.writeMicroseconds(pulseWidth);

      Serial.print("Duty Cycle: ");
      Serial.print(dutyCycle);
      Serial.print("%  Pulse: ");
      Serial.print(pulseWidth);
      Serial.println(" us");
    }
    else {
      Serial.println("Valid range: 5.0 to 10.0");
    }

    while (Serial.available())
      Serial.read();
  }
}