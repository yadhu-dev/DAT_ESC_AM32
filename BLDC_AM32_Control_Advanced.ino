#include <Servo.h>

Servo esc;

const int SERVO_PIN = 9;
const int POT_PIN   = A0;
const int DIR_PIN   = 2;   // Digital direction input

float dutyCycle = 7.5;
int lastPotValue;

const int potThreshold = 0;

void setup()
{
    Serial.begin(115200);

    pinMode(DIR_PIN, INPUT);

    esc.attach(SERVO_PIN);

    // Start neutral for 10 sec
    esc.writeMicroseconds(1500);
    delay(10000);

    lastPotValue = analogRead(POT_PIN);
}

void loop()
{
    int dir = digitalRead(DIR_PIN);
    int potValue = analogRead(POT_PIN);

    // Analog input has priority
    if (abs(potValue - lastPotValue) > potThreshold)
    {
        lastPotValue = potValue;

        if (dir == LOW)
        {
            // 7.5% -> 5.0%
            dutyCycle = 7.5 - ((potValue / 1023.0) * 2.5);
        }
        else
        {
            // 7.5% -> 10.0%
            dutyCycle = 7.5 + ((potValue / 1023.0) * 2.5);
        }
    }
    else if (Serial.available())
    {
        float serialValue = Serial.parseFloat();

        if (dir == LOW)
        {
            // Accept only 5.0 to 7.5
            if (serialValue >= 5.0 && serialValue <= 7.5)
                dutyCycle = serialValue;
        }
        else
        {
            // Accept only 7.5 to 10.0
            if (serialValue >= 7.5 && serialValue <= 10.0)
                dutyCycle = serialValue;
        }

        while (Serial.available())
            Serial.read();
    }

    int pulseWidth = (int)(dutyCycle * 200.0);

    esc.writeMicroseconds(pulseWidth);

    delay(20);   // 50 Hz
}