# Build log

What was done, in order, and why. One entry per step that worked. Details and photos are in [`setup-guide.md`](setup-guide.md).

## 1. Repo for code, tests and notes

- **What:** A Git repo with one folder per test sketch, a calibration sheet and a README.
- **Why:** Test sketches, angles and wiring change often. In a repo every state is saved and can be restored.
- **How:** Each test is its own Arduino sketch (a folder with an `.ino` file of the same name). The Uno runs one sketch at a time; uploading replaces the previous one.

## 2. First servo: the jaw

- **What:** SG90 servo on Uno pin 9, through the breadboard, tested with `tests/jaw/jaw_test` and `jaw_cycle`.
- **Why:** Start with one servo to learn wiring, uploading and the Serial Monitor before adding more.
- **How:** Brown to `−`, red to `+`, orange to an Uno pin. The `+`/`−` strips only carry power once something feeds them. Angles found: closed 0°, open 80°.

## 3. Separate power for the servos

- **What:** A USB cable with jumper ends (red `+`, blue `−`) feeds the strips. The wire from Uno `5V` to the strip was removed; Uno `GND` stays on the `−` strip.
- **Why:** Two servos draw more current than the Uno's 5V pin can give. Only one supply may feed a strip, and the servo signal needs the Uno's ground as reference.
- **How:** Uno on the Mac for code and data, the power cable in a USB port or charger. If the Uno disconnects when a servo moves, the supply is too weak: use a phone charger.

## 4. Neck pitch (nodding)

- **What:** Second servo on Uno pin 3, breadboard row 9, tested with `tests/neck/neck_nod`.
- **Why:** The neck only has a small range, so it moves slowly, 1° at a time, around a center.
- **How:** `STEP_DELAY` sets the speed, `RANGE` the angle each way. Range so far: 45° to 135°. Tests are sorted by body part (`tests/jaw`, `tests/neck`, …).

## 5. Left eye (looking left and right)

- **What:** Third servo on Uno pin 6, breadboard row 15, tested with `tests/eyes/eye_sweep`.
- **Why:** The eye turns through a gear and a curved rack, so it starts with a small range to check that the mechanism moves freely before going further.
- **How:** First tested on the neck's wires (pin 3, row 9), then given its own row and pin. Center 80°, range ±25° (55° to 105°). Type `r` in the Serial Monitor to release the servo if it hums without moving: a blocked servo gets hot.

## 6. Right eye

- **What:** Fourth servo on Uno pin 5, breadboard row 19, tested with `tests/eyes/eye_sweep_right`.
- **Why:** The right eye is mounted mirror-image to the left one, so the same angle can turn it the other way. The sketch has a `MIRRORED` switch so both eyes look the same way first.
- **How:** Started like the left eye (center 80°, 55° to 105°), then widened per side, because the eye turns further one way than the other. Both eye sketches now have a separate range for each side (`RANGE_BELOW`, `RANGE_ABOVE`) and print the angle at each end. Right eye: 45° below, 35° above the center (35° to 115°).
- **Error along the way:** The upload failed with `cannot open port /dev/cu.usbmodem…: No such file or directory`. The sketch had compiled fine; the Mac simply did not see the Uno, because the USB cable was not fully plugged in. Fix: push the cable in until the Uno's ON LED lights, then pick the `usbmodem` port again under Tools → Port (the number can change after replugging).

## 7. Lower lip

- **What:** Fifth servo on Uno pin 8, breadboard row 25, tested with `tests/lower_lip/lower_lip_sweep`. Separate from the jaw on pin 9. The left ear's planned pin moved from 8 to 4.
- **Why:** The lip should rest closed and only open from there, so the sketch starts at the closed angle, opens slowly and closes again. It never moves past closed.
- **How:** Closed 165°, open 80°. The closed angle is the bigger one because of how the servo is mounted. Type an angle in the Serial Monitor to fine-tune both values.
- **First attempt:** A sweep of ±20° around 90°. The servo only hummed and the lip did not move. With the power off, neither could be turned by hand, so something was jammed. The original Coglet uses the same kind of servo, so the SG90 should be strong enough once the lip moves freely. A sweep around a center also closed the lip further first before opening it, which is why the sketch now goes closed → open → closed.
- **Still open:** The lip jumps at the start, because a servo cannot report its position and goes to the closed angle at full speed. It also jerks while moving, likely friction at the pivot screw, or gear slack at the turnaround. Before unplugging, leave the lip closed so the next start has nothing to jump. A stronger servo is on hand as a backup, but not needed for now. The mouth code is to be refactored later ([issue #4](https://github.com/DannyDuckschDev/robotdog/issues/4)).
- **Error along the way:** Upload failed with `cannot open port /dev/cu.usbmodem…: Resource busy`. The browser bench was still connected to the Uno over Web Serial, and only one program can use the port at a time. Fix: click Disconnect in the bench (or close its tab) before uploading a sketch.
- **Error along the way:** Upload failed with `Device not configured` and `programmer is not responding`, ten attempts. The Mac had lost the Uno partway through because the USB cable was not fully plugged in. Fix: push the cable in until the ON LED lights and pick the `usbmodem` port again.

## 8. Neck base (turning left and right)

- **What:** Yaw servo in the Coglet base on Uno pin 10, breadboard row 30, tested with `tests/neck/neck_base`. The right ear's planned pin moved from 10 to 2.
- **Why:** The base turns the whole head, so the sketch moves it 1° every 20 ms and never leaves a safe range.
- **How:** Type an angle in the Serial Monitor, or `+` / `-` for 2° steps. Range 45° to 135° around a center of 90°, and that range works well.

## 9. Right ear

- **What:** Right ear servo, tested with `tests/ears/ear_right`. First tested on pin 10 (the neck yaw pin), then moved to its own pin 11. The planned pin moved from 2 to 11.
- **Why:** The ear tilts in one plane, from flat back through up to forward. Finding these angles first gives the poses for the emotion states later.
- **How:** The rest position is 0°, ear flat back. Angles found: up 40°, forward 100°, mechanical limit 125°. The ear cannot go further back than 0°, because the servo's range ends there. The sketch has the poses as `b` / `u` / `f` and never leaves 0° to 125°.
- **First attempt:** The sketch attached the servo at 90° on startup. A servo cannot report its position, so it rushed from 0° to 90° at full speed under load and the gears jammed with a loud grinding noise. Moving slowly to 90° works fine, so 90° is not a limit; the jump was the problem. Fix: the sketch starts detached, and `s` attaches it at the rest angle (0°). Everything after that moves 1° every 40 ms.
- **Error along the way:** Upload failed with `cannot open port /dev/cu.usbmodem…: No such file or directory` again. Same fix as before: replug the USB cable until the ON LED lights and pick the `usbmodem` port again under Tools → Port.
