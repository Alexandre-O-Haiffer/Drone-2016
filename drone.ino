// Project: Homemade Drone (2016) at 13 years old
// Description: Control of 4 brushless motors via Arduino Uno
//              using PWM and a potentiometer as throttle.


// Libraries 
#include <Servo.h>  // Standard library to generate PWM compatible with ESCs

// Hardware Definitions
#define PIN_ESC1 3    // ESC Front-Left
#define PIN_ESC2 5    // ESC Front-Right
#define PIN_ESC3 6    // ESC Rear-Left
#define PIN_ESC4 9    // ESC Rear-Right
#define PIN_POT A0    // Potentiometer for throttle control

// Servo Objects for ESCs
Servo esc1, esc2, esc3, esc4;

// PWM Signal Constants
const int PWM_MIN = 1000;   // Minimum pulse for ESC (off)
const int PWM_MAX = 2000;   // Maximum pulse for ESC (full power)

void setup() {
  // Initializes serial communication (monitoring)
  Serial.begin(9600);

  // Associates each ESC with its respective PWM pin
  esc1.attach(PINO_ESC1);
  esc2.attach(PINO_ESC2);
  esc3.attach(PINO_ESC3);
  esc4.attach(PINO_ESC4);

  // Sends minimum signal to calibrate or arm the ESCs
  esc1.writeMicroseconds(PWM_MIN);
  esc2.writeMicroseconds(PWM_MIN);
  esc3.writeMicroseconds(PWM_MIN);
  esc4.writeMicroseconds(PWM_MIN);

  Serial.println("Inicializando ESCs...");
  delay(5000);  // Wait time for arming/calibration
  Serial.println("Pronto para decolagem!");
}

void loop() {
  // Reads the potentiometer value (0 to 1023)
  int leituraPot = analogRead(PINO_POT);

  // Converts to PWM signal (1000 to 2000 microseconds)
  int sinalPWM = map(leituraPot, 0, 1023, PWM_MIN, PWM_MAX);

  // Sends the PWM signal to all ESCs
  esc1.writeMicroseconds(sinalPWM);
  esc2.writeMicroseconds(sinalPWM);
  esc3.writeMicroseconds(sinalPWM);
  esc4.writeMicroseconds(sinalPWM);

  // Monitoring via Serial
  Serial.print("Potenciômetro: ");
  Serial.print(leituraPot);
  Serial.print(" => PWM: ");
  Serial.println(sinalPWM);

  delay(20);  // Small delay to smooth the loop
}

