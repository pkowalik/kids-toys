# Wiring

It is the same in all nine toys. Use lead-free solder. Solder it once and test it on the table, before anything goes into a toy.

```
4 x AA (+) ── fuse ── switch ──┬── servo board V+ (the motors)
                                   ├── voltage board VIN
                                   └── 100k ──┬── 100k ── GND
                                              └── brain G8 (battery check)
4 x AA (−) ── GND of everything, joined together

voltage board OUT (5 V) ── diode 1N5817 ▶── brain 5V (red wire of the Grove plug)

brain Grove plug     black ── GND
                     yellow (G2) ── servo board SDA ── motion or camera board SDA
                     white  (G1) ── servo board SCL ── motion or camera board SCL
brain 3.3 V ── servo board VCC, motion board VIN
brain G5 ── touch pad 0 (copper foil inside the plastic)
brain G6 ── touch pad 1
brain G7 ── light, data in      5 V and GND ── light
```

**Rules that matter**

1. **Servo board VCC gets 3.3 V, V+ gets the batteries.** Swapping them can destroy the brain.
2. The diode's stripe points to the brain. It is meant to stop a computer's USB plug from powering the motors.
3. The fuse is soldered into the holder's own red lead, within 2 cm of the holder and before any plug, so no bare battery wire can be crushed. Never lay a wire under the holder or the door. Use a resettable one with a 1.5 A hold rating for toys with up to four motors, and 3 A for toys with more.
4. If you put plugs in the wires, use a different kind for battery power than for 5 V and for signals, so they can't be swapped. Label them.
5. Heat-shrink every joint. Keep wires away from moving parts and give them slack at every joint.
6. Take the batteries out before you change any wire.
7. Put a small resettable fuse (about 0.35 A hold) into the red lead of **each motor**. The program lets motors rest, but a leg that a child holds still, or a broken signal wire, could otherwise heat a motor inside the plastic. Check on the table that it cuts out within about a minute when you block the motor, and not while the toy moves.
8. The motion board may sit any way round. Switch the toy on while it stands on the floor: it learns which way is up in the first two seconds, and it doesn't move before that. In somebody's hands all motors switch off.
9. The camera board and the treasure chest have their own drawings on their toys' pages.

**First test, on the table:** batteries in, switch on. Nothing should get warm. Then open the Serial Monitor (see [SETUP](SETUP.md)): it should say `motors ok, sound ok, ears ok`.

If you haven't soldered before, ask somebody who has to check it before the batteries go in.
