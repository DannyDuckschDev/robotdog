// Right ear test: Uno pin 11 (first tested on pin 10, the neck yaw pin).
// Tilts the ear back and forth in one plane: flat back -> up -> forward.
//
// The servo is NOT attached at startup, because a servo cannot report its
// position: the first command would send it to the target at full speed
// and the gears jam (loud grinding). Start with "s" from the rest position.
//
// Serial Monitor, 9600 baud, "New Line":
//   s         = start: attach the servo at 0 (flat back, the rest position)
//   s 40      = start at another angle (only if the ear is already there)
//   a number  = move slowly to that angle
//   + 5 / -5  = move 5 degrees forward / back from the current angle
//   b / u / f = pose: flat back / straight up / forward
//   x         = detach: the servo stops holding (use it when it buzzes)
//   ?         = print the current angle
// Every move stays between MIN_ANGLE and MAX_ANGLE.

#include <Servo.h>

const int SERVO_PIN  = 11;
const int MIN_ANGLE  = 0;     // flat back, mechanical limit
const int MAX_ANGLE  = 125;   // forward, mechanical limit
const int BACK       = 0;     // pose: flat back (rest)
const int UP         = 40;    // pose: straight up
const int FORWARD    = 100;   // pose: forward
const int STEP_DELAY = 40;    // ms per degree: bigger = slower

Servo ear;
int current = BACK;

void moveTo(int target) {
  if (!ear.attached()) {
    Serial.println("Not attached. Start with: s");
    return;
  }
  target = constrain(target, MIN_ANGLE, MAX_ANGLE);
  while (current != target) {
    current += (target > current) ? 1 : -1;
    ear.write(current);
    delay(STEP_DELAY);
  }
}

void setup() {
  Serial.begin(9600);
  Serial.println("Right ear test. Servo is off. Start with: s");
}

void loop() {
  if (!Serial.available()) return;

  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.length() == 0) return;

  char c = tolower(line.charAt(0));

  if (c == 's') {
    current = constrain(line.substring(1).toInt(), MIN_ANGLE, MAX_ANGLE);
    ear.write(current);          // set the angle before attaching
    ear.attach(SERVO_PIN);
    Serial.println("Attached.");
  } else if (c == 'x') {
    ear.detach();
    Serial.println("Released. Start again with: s");
    return;
  } else if (c == 'b') {
    moveTo(BACK);
  } else if (c == 'u') {
    moveTo(UP);
  } else if (c == 'f') {
    moveTo(FORWARD);
  } else if (c == '+' || c == '-') {
    moveTo(current + line.toInt());
  } else if (isDigit(c)) {
    moveTo(line.toInt());
  } else if (c != '?') {
    Serial.println("Unknown command.");
    return;
  }

  Serial.print("Right ear: ");
  Serial.println(current);
}
