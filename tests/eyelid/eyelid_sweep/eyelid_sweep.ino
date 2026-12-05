// Eyelid test: Uno pin 7 (not wired yet, see the README to-dos).
// Starts at CLOSED, opens slowly to OPEN, closes again. Does that CYCLES
// times after upload and prints the angle at each end.
//
// First calibration (tested on pin 8): closed 210, open 50. Not final: the
// lids start too far up, probably because the servo can't go past 180, so
// 210 ends up as 180. Find a closed angle within 0-180, then put both angles
// in here and in docs/calibration.md.
//
// Serial Monitor, 9600 baud, "New Line":
//   Enter     = open and close again
//   a number  = move slowly to that angle (to find the exact closed/open angles)
//   c         = use the current angle as CLOSED (until the next upload)
//   o         = use the current angle as OPEN (until the next upload)
//   r         = release the servo
// If the servo hums without moving, type r: a blocked servo gets hot.

#include <Servo.h>

const int SERVO_PIN = 7;
const int STEP_DELAY = 20;   // ms per degree: bigger = slower
const int PAUSE = 300;       // ms to hold at each end
const int CYCLES = 5;        // open/close movements per run

int closedAngle = 210;        // 120 - half closed
int openAngle = 50;          // first guess, calibrate
int current = closedAngle;

Servo lid;

void moveTo(int target) {
  if (!lid.attached()) lid.attach(SERVO_PIN);
  while (current != target) {
    current += (target > current) ? 1 : -1;
    lid.write(current);
    delay(STEP_DELAY);
  }
  Serial.print("At ");
  Serial.println(current);
}

void cycle() {
  moveTo(closedAngle);       // always start from closed
  delay(PAUSE);
  for (int i = 0; i < CYCLES; i++) {
    moveTo(openAngle);
    delay(PAUSE);
    moveTo(closedAngle);
    delay(PAUSE);
  }
  Serial.println("Done. Enter = again, number = move there, c/o = save closed/open, r = release.");
}

void printAngles() {
  Serial.print("Closed ");
  Serial.print(closedAngle);
  Serial.print(", open ");
  Serial.println(openAngle);
}

void setup() {
  Serial.begin(9600);
  lid.write(closedAngle);    // set position before attaching to avoid a jump
  lid.attach(SERVO_PIN);
  delay(1000);
  Serial.print("Eyelid test. ");
  printAngles();
  cycle();
}

void loop() {
  if (!Serial.available()) return;

  String line = Serial.readStringUntil('\n');
  line.trim();

  if (line.length() == 0) {
    cycle();
  } else if (line == "r" || line == "R") {
    lid.detach();
    Serial.println("Released. Enter or a number moves it again.");
  } else if (line == "c" || line == "C") {
    closedAngle = current;
    printAngles();
  } else if (line == "o" || line == "O") {
    openAngle = current;
    printAngles();
  } else if (isDigit(line[0])) {
    moveTo(constrain(line.toInt(), 0, 180));
  }
}
