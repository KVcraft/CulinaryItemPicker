/* Robot Arm Control with Arduino
   https://srituhobby.com
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver srituhobby = Adafruit_PWMServoDriver();

// Define servo motors
#define BASE 0
#define SHOULDER 1
#define ELBOW 2
#define CLAW 3

// Function to convert degrees to PWM values
int angleToPWM(int angle) {
  return map(angle, 0, 180, 150, 600);
}

void setup() {
  Serial.begin(9600);
  srituhobby.begin();
  srituhobby.setPWMFreq(60);

  // Set servos to initial positions
  srituhobby.setPWM(BASE, 0, angleToPWM(70));     // Base at 90°
  srituhobby.setPWM(SHOULDER, 0, angleToPWM(60)); // Shoulder at 50°
  srituhobby.setPWM(ELBOW, 0, angleToPWM(110));   // Elbow at 120°
  srituhobby.setPWM(CLAW, 0, angleToPWM(140));    // Claw at 180° (closed)

  delay(3000);
}

void loop() {

  if(Serial.available()){
  int RX = Serial.read();
  if(RX == 1){
    Serial.println(RX);
    Arm_Pick();
    delay(10000);
    Arm_Drop();
    RX = 0;
  }
}
}

void Arm_Pick(){
  // Step 1: Open Claw (0°)
  for (int pos = 180; pos >= 140; pos--) {
    srituhobby.setPWM(CLAW, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  // Step 2: Move Shoulder to 90°
  for (int pos = 60; pos <= 100; pos++) {
    srituhobby.setPWM(SHOULDER, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  // Step 3: Close Claw (180°)
  for (int pos = 140; pos <= 180; pos++) {
    srituhobby.setPWM(CLAW, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

   for (int pos = 110; pos <= 140; pos++) {
    srituhobby.setPWM(ELBOW, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  // Step 4: Move Shoulder back to 50°
  for (int pos = 100; pos >= 60; pos--) {
    srituhobby.setPWM(SHOULDER, 0, angleToPWM(pos));
    delay(10);
  }
  delay(1000); // Wait before repeating
}

void Arm_Drop() {
  // Step 1: Move Base from 90° to 0°
  for (int pos = 70; pos <= 180; pos++) {
    srituhobby.setPWM(BASE, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  // Step 2: Move Shoulder to 90°
  for (int pos = 60; pos <= 100; pos++) {
    srituhobby.setPWM(SHOULDER, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  // Step 3: Open Claw (0°)
  for (int pos = 180; pos >= 140; pos--) {
    srituhobby.setPWM(CLAW, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  // Step 4: Move Shoulder back to 20°
  for (int pos = 100; pos >= 60; pos--) {
    srituhobby.setPWM(SHOULDER, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  // Step 5: Close Claw (180°)
  for (int pos = 140; pos <= 180; pos++) {
    srituhobby.setPWM(CLAW, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  // Step 6: Move Base back to 90°
  for (int pos = 180; pos >= 70; pos--) {
    srituhobby.setPWM(BASE, 0, angleToPWM(pos));
    delay(10);
  }
  delay(500);

  for (int pos = 140; pos >= 110; pos--) {
    srituhobby.setPWM(ELBOW, 0, angleToPWM(pos));
    delay(10);
  }
  delay(1000); // Wait before repeating
}




