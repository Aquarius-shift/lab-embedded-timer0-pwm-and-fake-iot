#include <stdio.h>
constexpr int INPUT=0, OUTPUT=1, B11111000=248, B00000010=2;
unsigned char TCCR0B = 3; // Uno startup
int power[20]{}, sensor[20]{};
unsigned long wall = 0;
void pinMode(int, int) {}
int digitalRead(int pin) { return sensor[pin]; }
void analogWrite(int pin, int value) { power[pin] = value; }
unsigned long millis() {
  const int divisor[] = {0, 1, 8, 64, 256, 1024, 0, 0};
  int d = divisor[TCCR0B & 7];
  return d ? wall * 64 / d : 0;
}
#include "../firmware/line_follower.ino"

int main() {
  setup();
  sensor[LEFT_IR] = 1;
  loop();
  printf("%d %d %d %d ", LEFT_PWM, RIGHT_PWM, power[LEFT_PWM], power[RIGHT_PWM]);
  sensor[LEFT_IR] = 0;
  for (wall = 1; wall <= 1500; ++wall) {
    loop();
    if (!power[LEFT_PWM] && !power[RIGHT_PWM]) break;
  }
  printf("%lu %lu\n", wall, millis());
}

