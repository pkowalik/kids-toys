# Baby dragon: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Small Phillips screwdriver for M2 screws, 2 mm hex key, long, Soldering iron, Wire strippers and cutters, Multimeter, Tweezers, Calipers, Computer and USB-C data cable.

## Before you start

1. **Check one motor before you print**
   - Makers differ, so measure one: the case should be about 22.8 × 12.2 mm, and 32.2 mm across the ears.
   - Print just the neck. The motor should drop in with no force.
   - If it doesn't, change the motor or its size in the model before you print the rest.

2. **Cut the motor arms and center the motors**
   - On three long arms, cut just past the fourth hole, about 13 mm from the middle, and round the end.
   - Load the dragon's program by USB, plug in the motors and run centering. Throw out any that buzzes or sticks.
   - Don't turn a shaft by hand after this.

## Put it together

3. **Clean up the prints**
   - If your printer can, print the egg, door, body and head in tough PLA or PETG. They crack less than plain PLA.
   - Pull out all supports, also inside the head and the neck.
   - Sand anything sharp, above all the zigzag edges and the horns.
   - The shell should drop onto the lower half and lift off with no pull.

4. **Set the nuts in the egg**
   - Push an M3 nut into the slot of each of the six posts, from inside.
   - Look down the screw hole: the nut must sit in line with it. A tiny drop of super glue at its edge keeps it there.

5. **Slide the boards into their rails**
   - Servo board at the back, plugs facing in. Motion sensor at the side.
   - Brain at the front, USB socket down, with the side that has the speaker and microphone against the small holes.

6. **Solder the signal wires**
   - From the brain run 3V3, G, G2 (SDA) and G1 (SCL) to the motion sensor, and on to the servo board's VCC, GND, SDA and SCL.
   - Use 3V3 here, not 5V.
   - Leave loose leads of 250 mm on G5 and G6 for the two touch pads, and 5V, G and G7 for the light. The head's pad needs 350 mm.

7. **Fit the switch in the bottom door**
   - Solder a red lead of 150 mm to two neighboring lugs, and cover them with heat-shrink.
   - Drive its two M2 screws. The knob should sit inside its recess.

8. **Tie the battery holder down**
   - Stick the regulator down with foam tape.
   - Pass a cable tie up through the two slots and over the holder, not over the cells, so that the cells can still come out. Trim it flush.

9. **Keep the door screws in the door**
   - Push both M3 × 12 mm screws through the door from below, and roll a small O-ring onto each from above, right down to the door.
   - Undone screws should now stay in the door. Replace a ring that slips off by itself.

10. **Solder the power wires**
   - Work with no cells in the holder. Cover every joint with heat-shrink.
   - Put a small resettable fuse, about 0.35 A hold, into the red lead of each motor.
   - Solder the 1.5 A fuse into the holder's own red lead, within 2 cm of the holder and before any plug. From there it goes to the switch. The other lug goes to VIN on the regulator, and to V+ on the servo board.
   - Holder black goes to GND on the regulator and on the servo board.
   - VOUT goes through the diode to 5V on the brain, stripe toward the brain.
   - Two 100 kΩ resistors in a row from switched red to black: their middle goes to G8.
   - Put a plug in every wire between door and egg.

11. **Make the belly glow**
   - Cut copper foil to 24 × 22 mm with a 12 mm hole in its middle, and stick it inside the belly. Solder the G6 lead to its edge.
   - Solder 5V, G and G7 to the light, then slide it into its slot, facing the belly.

12. **Mount the turning motor**
   - Put it in from below, shaft up, with the long side toward the dragon's right. Drive two M2 × 6 mm screws.
   - With the motor centered, press on its cut-off arm so that it points to the belly, and fit the small screw.

13. **Mount the nodding motor in the neck**
   - Feed its lead down the channel first, then the motor. Drive two M2 × 8 mm screws.
   - Pull the G5 lead for the head down the same channel.
   - Press the cut-off arm on so that it points straight up, and fit its screw.

14. **Set the neck on and close the collar**
   - Lead the wires through the curved slot, then lower the neck over the motor arm.
   - Put a nut in each collar slot. Bring the halves in from the sides, and drive four M3 × 10 mm locking screws from below.
   - Turn the neck gently by hand: it should move freely and not lift.

15. **Screw the eyes in**
   - Push each eye into its socket from the front, sparkle at the top, until it sits on the solid floor.
   - From inside, drive two M2 × 8 mm screws through the floor into each eye. Stop when they're snug.
   - Push and pull each eye hard. It must not move.

16. **Close the head**
   - Line the hollow under the crown with 22 × 26 mm of foil, and solder the G5 lead to it. Leave a small loop of slack.
   - Put four nuts in their slots (one goes in from under the cheek), and lay the horns' wide feet in the front half.
   - Bring both halves together over the neck's ball, so that they take the pin and the motor arm. Drive four M3 × 12 mm locking screws.

17. **Put the wing motor on its gear**
   - Press an M3 nut into the deep end of each gear.
   - With the motor centered to 0 of the wings, press its cut-off arm on and fit the small screw. Then push the arm into the first gear, and mesh the second gear with it, teeth to teeth, both arm slots pointing down.

18. **Slide in the motor with both gears**
   - Hold the motor and the two meshed gears together, and slide all three in from below as one.
   - Hold them up until the wings are on.

19. **Screw the wings on**
   - Push each wing's square end through the back into its gear, pointing straight up. Drive one new M3 × 16 mm locking screw, with a nylon patch, in each. An ordinary screw can work loose here.
   - Stop when it's snug. Move one wing: the other should follow, with a paper-thin gap to the back.

20. **Slide in the belly and fit the keeper**
   - Slide the belly up behind its window. Lead its wires over the keeper's notch.
   - The keeper holds up the belly and the wing motor. Drive three M2 × 8 mm screws.

21. **Test it on the bench**
   - Plug nod into 0, turn into 1 and wings into 2. Put four charged AA NiMH cells in.
   - Switch on and run each motor. Touch the head and the belly, and see the glow.
   - Switch off at once if anything smells, gets hot or buzzes without moving.

22. **Screw the dragon into the egg**
   - Tuck the wires in. None may lie across a post or near the gears.
   - Drive four M3 × 12 mm screws. All four heads should sit below the floor.

23. **Close the bottom door**
   - Drive both screws snug. They stay in the door when it opens. An adult opens this door to charge the cells in their charger.

24. **Check it before a child plays**
   - Do the pull, push, drop and finger tests in docs/SAFETY.md. Drop the toy four times from 0.9 m with the cells in. Pull and push hard on the horns, eyes, wings, belly, head and bottom door. Nothing may come off or crack.
   - Run every motion, and feel for pinching spots and warm places.
   - Have someone who knows electronics check the wiring and the battery. Check the toy again every week, and stop using it if a part cracks.
