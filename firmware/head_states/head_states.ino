// Head states: left eye, right eye, eyelid, right ear together.
//
// First version of the emotion sketch. Each emotional state is a POSE:
// one target angle per servo. All servos move towards their targets at the
// same time, 1 degree per step, without delay(), so the sketch never blocks.
// For now you pick the state in the Serial Monitor; the distance sensor
// takes over that job in the next version.
//
// Wiring (see bench/wiring.json):
//   left eye pin 6 (row 15), right eye pin 5 (row 19),
//   eyelid pin 7 (row 40), right ear pin 11 (row 35).
//   Servo power from the phone charger on the + / - strips,
//   Uno GND on the - strip.
//
// Serial Monitor, 9600 baud, "New Line":
//   s = start: attach the servos at their rest angles (nothing moves before)
//   1 = relaxed   2 = alert   3 = afraid
//   b = blink once
//   p = park: move slowly to the rest pose, then release all servos.
//       Always park before unplugging, so the next start has nothing to jump.
//   x = release all servos at once (emergency stop when something buzzes)
//   ? = print all angles

#include <Servo.h>

// The three states, ordered by level: a higher number = more stressed.
// The order matters for the flowchart: the dog switches up to a higher
// state at once, but only steps down one level after it has been calm.
// (Declared at the top so the Arduino IDE knows the type before any
// function uses it.)
enum State { RELAXED = 0, ALERT = 1, AFRAID = 2 };
State state = RELAXED;

// ---------------------------------------------------------------------------
// One animated servo: knows where it is, where it should go and how fast.
// ---------------------------------------------------------------------------
struct Joint {
  const char *name;
  byte pin;
  byte minAngle, maxAngle;   // mechanical limits, never exceeded
  byte current;              // angle the servo is at now
  byte target;               // angle it is moving towards
  byte stepMs;               // ms per degree: bigger = slower
  unsigned long lastStep;    // millis() of the last 1-degree step
  Servo servo;
};

// name,        pin, min, max, start, target, ms/deg
Joint eyeL   = { "Left eye",   6,  55, 105,  80,  80, 15, 0 };
Joint eyeR   = { "Right eye",  5,  35, 115,  80,  80, 15, 0 };
Joint eyelid = { "Eyelid",     7,  50, 180,  50,  50, 10, 0 };
Joint earR   = { "Right ear", 11,  10, 125,  10,  10, 25, 0 };

Joint *joints[] = { &eyeL, &eyeR, &eyelid, &earR };
const byte JOINT_COUNT = 4;

// Rest pose, same order as joints[]: where each part sits when the power
// is off. Start and park both use it.
const byte REST[] = { 80, 80, 50, 10 };

// Called every loop(): moves the servo ONE degree if it is time to.
// Returns immediately otherwise, so all servos move "at once".
void updateJoint(Joint &j) {
  if (!j.servo.attached() || j.current == j.target) return;
  if (millis() - j.lastStep < j.stepMs) return;
  j.lastStep = millis();
  j.current += (j.target > j.current) ? 1 : -1;
  j.servo.write(j.current);
}

void setTarget(Joint &j, int angle) {
  j.target = constrain(angle, j.minAngle, j.maxAngle);
}

// ---------------------------------------------------------------------------
// Gaze: both eyes look the same way. -1.0 = fully to one side, 0 = center,
// +1.0 = fully to the other side. The right eye is mounted mirror-image,
// so its angle goes the opposite way.
// ---------------------------------------------------------------------------
const int EYE_CENTER = 80;

void lookAt(float gaze) {
  setTarget(eyeL, EYE_CENTER + gaze * 25);   // 55 .. 105
  setTarget(eyeR, EYE_CENTER - gaze * 35);   // 115 .. 45 (mirrored)
}

// Eyelid: 50 = open, 180 = as far down as it goes now.
const int LID_OPEN = 50;
const int LID_HALF = 115;
const int LID_DOWN = 180;

// Right ear poses (docs/calibration.md)
const int EAR_BACK    = 10;    // flat back (0 presses on the stop and hums)
const int EAR_UP      = 40;    // straight up
const int EAR_FORWARD = 100;   // forward

// ---------------------------------------------------------------------------
// States = poses. Change the numbers here to tune the emotions.
// ---------------------------------------------------------------------------
// Blink state (used by setState and the blink code below)
bool blinking = false;
byte lidBeforeBlink = LID_OPEN;

void setState(State s) {
  state = s;
  blinking = false;               // a new state cancels a running blink
  eyelid.stepMs = 10;
  switch (s) {
    case RELAXED:                 // soft: ears halfway up, eyes open, center
      lookAt(0);
      setTarget(eyelid, LID_OPEN);
      setTarget(earR, 20);
      earR.stepMs = 25;
      Serial.println("State: relaxed");
      break;
    case ALERT:                   // attention forward: ears forward, eyes wide
      lookAt(0);
      setTarget(eyelid, LID_OPEN);
      setTarget(earR, EAR_FORWARD);
      earR.stepMs = 8;            // ears react fast
      Serial.println("State: alert");
      break;
    case AFRAID:                  // ears pinned back, looks away, lid half down
      lookAt(-1);
      setTarget(eyelid, LID_HALF);
      setTarget(earR, EAR_BACK);
      earR.stepMs = 5;            // ears snap back
      Serial.println("State: afraid");
      break;
  }
}

// ---------------------------------------------------------------------------
// Blink: close the lid, then reopen to the lid angle of the current state.
// Runs as a small sequence without blocking.
// ---------------------------------------------------------------------------

void startBlink() {
  if (blinking) return;
  blinking = true;
  lidBeforeBlink = eyelid.target;
  eyelid.stepMs = 2;              // blinks are fast
  setTarget(eyelid, LID_DOWN);
}

void updateBlink() {
  if (!blinking) return;
  if (eyelid.target == LID_DOWN && eyelid.current == LID_DOWN) {
    setTarget(eyelid, lidBeforeBlink);           // lid reached bottom: reopen
  } else if (eyelid.target == lidBeforeBlink && eyelid.current == lidBeforeBlink) {
    blinking = false;                            // back open: done
    eyelid.stepMs = 10;
  }
}

// ---------------------------------------------------------------------------

// Park: move to the rest pose, release everything once all servos are there.
bool parking = false;

void startPark() {
  blinking = false;
  for (byte i = 0; i < JOINT_COUNT; i++) setTarget(*joints[i], REST[i]);
  parking = true;
  Serial.println("Parking...");
}

void updatePark() {
  if (!parking) return;
  for (byte i = 0; i < JOINT_COUNT; i++)
    if (joints[i]->current != joints[i]->target) return;   // still moving
  for (byte i = 0; i < JOINT_COUNT; i++) joints[i]->servo.detach();
  parking = false;
  Serial.println("Parked and released. Safe to unplug. s starts again.");
}

bool attachedAll() {
  for (byte i = 0; i < JOINT_COUNT; i++)
    if (!joints[i]->servo.attached()) return false;
  return true;
}

// Attach one servo at a time at its rest angle.
void startServos() {
  for (byte i = 0; i < JOINT_COUNT; i++) {
    Joint &j = *joints[i];
    if (j.servo.attached()) continue;
    j.current = REST[i];
    j.target = REST[i];
    j.servo.write(j.current);   // set the angle BEFORE attaching
    j.servo.attach(j.pin);
    delay(300);                 // only here, so they don't all start at once
  }
  Serial.println("Started at rest pose.");
}

void printAngles() {
  for (byte i = 0; i < JOINT_COUNT; i++) {
    Serial.print(joints[i]->name);
    Serial.print(": ");
    Serial.print(joints[i]->current);
    Serial.print(i < JOINT_COUNT - 1 ? "  " : "\n");
  }
}

void handleSerial() {
  if (!Serial.available()) return;
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.length() == 0) return;

  char c = tolower(line.charAt(0));

  if (c == 'x') {
    parking = false;
    for (byte i = 0; i < JOINT_COUNT; i++) joints[i]->servo.detach();
    Serial.println("All servos released. s starts again.");
    return;
  }
  if (c == '?') { printAngles(); return; }
  if (c == 's') { startServos(); setState(RELAXED); return; }

  if (!strchr("123bp", c)) {
    Serial.println("Commands: s start, 1 relaxed, 2 alert, 3 afraid, b blink, p park, x release, ? angles");
    return;
  }
  if (!attachedAll()) {
    Serial.println("Servos are off. Start with: s");
    return;
  }

  parking = false;
  if      (c == '1') setState(RELAXED);
  else if (c == '2') setState(ALERT);
  else if (c == '3') setState(AFRAID);
  else if (c == 'b') startBlink();
  else if (c == 'p') startPark();
}

void setup() {
  Serial.begin(9600);
  // Nothing is attached here: the servos stay off until you type s.
  // A servo cannot report its position, so attaching makes it rush to the
  // angle at full speed. Park (p) before unplugging to keep that jump small.
  Serial.println("Head states. Servos are off.");
  Serial.println("s start, 1 relaxed, 2 alert, 3 afraid, b blink, p park, x release, ? angles");
}

void loop() {
  handleSerial();
  updateBlink();
  updatePark();
  for (byte i = 0; i < JOINT_COUNT; i++) updateJoint(*joints[i]);
}
