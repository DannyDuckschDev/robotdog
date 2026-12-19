# Servo calibration

Angles found with the test sketches. Fill a row in once the servo is mounted in the mechanism, since the limits depend on how the horn is fitted.

If a servo buzzes or strains at an angle, it has hit a mechanical stop. Back off a few degrees and use that as the limit.

| Servo | Uno pin | Min angle | Max angle | Neutral | Notes |
|---|---|---|---|---|---|
| Mouth (jaw) | 9 | | | | min = closed, max = open |
| Lower lip | 8 | 80 | 165 | 165 | row 25; min = open, max = closed; neutral is closed; tested with `tests/lower_lip/lower_lip_sweep` |
| Yaw (neck) | 10 | 45 | 135 | 90 | row 30; tested with `tests/neck/neck_base`; range works well |
| Pitch (neck) | 3 | | | | |
| Roll (neck) | — | | | | not used for now |
| Left eye | 6 | 55 | 105 | 80 | tested with `tests/eyes/eye_sweep` |
| Right eye | 5 | 35 | 115 | 80 | row 19, mirrored; 45° below the center, 35° above |
| Eyelid | 7 | | | | |
| Left ear | 4 | | | | |
| Right ear | 11 | 0 | 125 | 0 | min = flat back (rest), max = forward limit; poses: flat back 0°, up 40°, forward 100°; tested with `tests/ears/ear_right` |
