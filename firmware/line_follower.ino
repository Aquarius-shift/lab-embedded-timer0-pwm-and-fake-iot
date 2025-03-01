const int LEFT_PWM = 5, RIGHT_PWM = 6;
const int LEFT_IR = 7, RIGHT_IR = 8;
unsigned long lastSeen;

void setup() {
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);
  pinMode(LEFT_PWM, OUTPUT);
  pinMode(RIGHT_PWM, OUTPUT);
  TCCR0B = TCCR0B & B11111000 | B00000010;
  lastSeen = millis();
}

void loop() {
  bool left = digitalRead(LEFT_IR);
  bool right = digitalRead(RIGHT_IR);
  unsigned long now = millis();
  if (left || right) lastSeen = now;

  if (now - lastSeen >= 1000UL) {
    analogWrite(LEFT_PWM, 0);
    analogWrite(RIGHT_PWM, 0);
  } else {
    analogWrite(LEFT_PWM, right && !left ? 180 : 100);
    analogWrite(RIGHT_PWM, left && !right ? 180 : 100);
  }
}
