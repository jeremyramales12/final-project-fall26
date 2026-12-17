#include <Servo.h>

// These are our variables with the pin layout.
//Its very important to use const here so we don't send current to an incorrect pin via accidental reassignment.
const int SERVO_PIN = 9; // controls the servos position
const int TRIG_PIN  = 10; // Tells the ultrasonic to emit soundwaves
const int ECHO_PIN  = 11; // This receives a pulse with the sounds travel time

// Our servo IRL can only have 180 degree max rotation
const int MIN_ANGLE = 0;
const int MAX_ANGLE = 180;
const int STEP_DELAY_MS = 35; // This can be changed but 35 ms is usually a good number

// Referencing the servo class. This is built with tinkercads built in class.
Servo radarServo;

/*
	Read distance function
    returns a distance in cm
*/
long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1; // Out of range so don't return anything
  }

  return (duration * 0.0343) / 2; // convert time to distance
}

/*
	Scan angle and read distance code
	Return the current angle of the servo and scan at that angle
*/
void scanAtAngle(int angle) {
  radarServo.write(angle);
  delay(STEP_DELAY_MS);

  long distanceCm = readDistanceCm();
  Serial.print("Angle: ");
  Serial.print(angle);
  Serial.print(" deg  & Distance: ");

  if (distanceCm < 0) {
    Serial.println("Out of range");
  } else {
    Serial.print(distanceCm);
    Serial.println(" cm");
  }
}

// Set up at baud rate 9600 which means 9600 bits per second
// We'll increase it for our actual model  which is an  esp32 and thats  much faster
void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  radarServo.attach(SERVO_PIN);
  radarServo.write(MIN_ANGLE);
  delay(500);
}

// Loop to change angle by 2.
void loop() {
  for (int angle = MIN_ANGLE; angle <= MAX_ANGLE; angle += 2) {
    scanAtAngle(angle);
  }

  for (int angle = MAX_ANGLE; angle >= MIN_ANGLE; angle -= 2) {
    scanAtAngle(angle);
  }
}
