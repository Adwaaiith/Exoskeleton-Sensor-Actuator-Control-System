
const int POT = A0;
const int ENA = 9;
const int IN1 = 8;
const int IN2 = 7;

const int MIN_ANGLE_LIMIT = 10;
const int MAX_ANGLE_LIMIT = 160;

const int MOTOR_SPEED_ASSIST = 200;

void driveMotor(int speedPWM, bool forward) {
  analogWrite(ENA, speedPWM);
  if (forward) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  }
}

void stopMotor() {
  analogWrite(ENA, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  stopMotor();

  Serial.println("Exoskeleton Joint Controller Initialized");
}

void loop() {
  int rawAngleADC = analogRead(POT);
  int currentAngle = map(rawAngleADC, 0, 1023, 0, 180);

  Serial.print("Angle: ");
  Serial.print(currentAngle);
  Serial.print(" deg | Status: ");

  if (currentAngle < MIN_ANGLE_LIMIT || currentAngle > MAX_ANGLE_LIMIT) {
    stopMotor();
    Serial.println("OUT_OF_BOUNDS | Motor Halted");
  } 
  else if (currentAngle < 60) {
    driveMotor(MOTOR_SPEED_ASSIST, true);
    Serial.println("ASSIST_EXTENSION | Driving Forward");
  } 
  else if (currentAngle > 120) {
    driveMotor(MOTOR_SPEED_ASSIST, false);
    Serial.println("ASSIST_FLEXION | Driving Reverse");
  } 
  else {
    stopMotor();
    Serial.println("NEUTRAL_ZONE | Motor Standby");
  }

  delay(100);
}