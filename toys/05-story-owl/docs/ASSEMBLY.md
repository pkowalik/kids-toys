# Story owl: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Small Phillips screwdriver for M2 screws, long, 2 mm hex key, long, Soldering iron, Wire strippers and cutters, Multimeter, Calipers, Computer and USB-C data cable.

## Before you start

1. **Pick a tough plastic**
   - If your printer can, print the wings, body, head and stump in tough PLA or PETG. Plain PLA can break into sharp pieces in a fall.
   - Print one wing first, to see that it fits its gear.

2. **Check one motor before you print**
   - Makers differ, so measure one: the case should be about 22.8 × 12.2 mm, and 32.2 mm across the ears.
   - Print just the neck. The motor should drop in with no force.
   - If it doesn't, change the motor or its size in the model before you print the rest.

3. **Cut the motor arms and center the motors**
   - On three long arms, cut just past the fourth hole, about 13 mm from the middle, and round the end.
   - Load the owl's program by USB, plug in the motors and run centering. Throw out any that buzzes or sticks.
   - Don't turn a shaft by hand after this.

## Put it together

4. **Clean up the prints**
   - Pull out all supports, above all inside the head, the lids and the wing room.
   - Sand every sharp edge.

5. **Put the boards in the stump**
   - Turn the stump over. Push both door nuts into the posts from the inside.
   - Slide the brain into its dock at the front, USB socket toward the door, speaker toward the small holes. Slide the servo board into the back rails, plugs facing in.

6. **Solder the signal wires**
   - Use lead-free solder and fresh air.
   - Run 3V3, G, G2 (SDA) and G1 (SCL) from the brain to VCC, GND, SDA and SCL on the servo board. Use 3V3 here, not 5V.
   - Leave long leads on G5 and G6 for the touch pads, and on 5V, G and G7 for the light. Put a 4-pin plug in the light and pad leads.

7. **Fit the switch in the door**
   - Solder a red lead of 150 mm to two neighboring lugs, and cover them with heat-shrink.
   - Drive two M2 × 5 mm screws. The knob should sit inside its recess.

8. **Tie down the battery holder**
   - Stick the regulator down with foam tape.
   - Pass a cable tie up through the two slots and over the holder, not over the cells, so that they can still come out. Trim it flush.

9. **Keep the door screws in the door**
   - Push both M3 × 10 mm screws through from below, and press a nylon holding washer onto each from above.
   - Undone screws should stay in the door.

10. **Solder the power wires**
   - Work with no cells in the holder. Cover every joint with heat-shrink.
   - Put a small resettable fuse, about 0.35 A hold, into the red lead of each motor.
   - Solder the 1.5 A fuse into the holder's own red lead, within 2 cm of the holder and before any plug. From there it goes to the switch. The other lug goes to VIN on the regulator, and to V+ on the servo board.
   - Holder black goes to GND on both.
   - VOUT goes through the diode to 5V on the brain, stripe toward the brain.
   - Two 100 kΩ resistors in a row from switched red to black: their middle goes to G8.
   - Use the 2-pin plug for battery power and the 3-pin plug for 5 V and G8, so that they can't be swapped.

11. **Put the moon in**
   - Drive two M2 × 5 mm screws from inside.
   - Solder 5V, G and G7 leads to the light, then press it into its seat, facing the moon. Hold it with a strip of tape.

12. **Join the neck and its motor**
   - Press a cut-off arm into the slot under the neck. With the turning motor centered, push its shaft into the arm, so that its long side points to the owl's right.
   - Fit the small screw from above.

13. **Put each eye in its lid**
   - Hold an eye inside its lid, pupil to the front, sparkle at the top. Push an M3 × 35 mm screw in from the side, through the lid, the eye and the middle hub.
   - The lids should swing with no rub.

14. **Mount the eyelid motor**
   - Slide it in from the side and drive two M2 × 6 mm screws. Lead its wire down through the slot in the neck.
   - Center the motor to 0 of the lids, press its cut-off arm on, and fit the small screw.

15. **Screw the eyes on**
   - Set the eyes and lids on the two arms from the front, lids open, gears meshed.
   - Drive four M2 × 8 mm screws from below. Push and pull hard on each eye. It must not move.

16. **Slide in the wing gears**
   - Press an M3 nut into the deep end of each gear. Press the last cut-off arm into the left gear. The gear room keeps it there, so it needs no screw.
   - Mesh the gears with their square holes level with each other, and slide both up from below. Look through the two round holes to line them up.

17. **Fit the wing motor**
   - With the motor centered to 0 of the wings, push it in from the front until its shaft sits in the arm. Drive two M2 × 8 mm screws.

18. **Slide in the neck**
   - Slide the neck with its motor into the back half from the front. The rim goes into its groove.
   - Stick a 2 mm pad of foam tape on the front of the motor case, so that the closed body holds it.
   - Lead both wires down the slots.

19. **Close the body**
   - Put two nuts into the wide slot in the front half, and one in each lower slot of both halves.
   - Bring the halves together over the neck's rim. Drive two M3 × 14 mm locking screws from the back.
   - Turn the neck gently by hand: it should move freely and not lift.

20. **Screw the wings on**
   - Mint with one dot goes on the owl's left, coral with two dots on its right.
   - Thread each pad's wire through its gear and down to the stump. Push the square end into the gear, tip pointing out and a little down.
   - Drive an M3 × 18 mm locking screw into each. It should turn stiffly for its last few turns. If it doesn't, stop and use a new one.
   - Don't use liquid threadlocker, since it can crack PLA.
   - Move one wing: the other should follow.

21. **Fit the face and beak**
   - Lay the beak into its hole from behind the face. Set the head's front half over them, and drive three M2 × 5 mm screws from inside.
   - Pull hard on the beak. It must stay.

22. **Close the head**
   - Slide four nuts into the front half from the eye openings outward, until the holes line up.
   - Bring the front and back halves together around the neck. The small key at the back goes into its slot. Drive four M3 × 16 mm locking screws. All should turn stiffly at the end.

23. **Screw the owl to the stump**
   - Lay the feet on the stump and lead all wires down through the holes.
   - Set the owl on top, and drive four M3 × 14 mm screws from below.

24. **Test it on the bench**
   - Plug head into 0, eyelids into 1 and wings into 2. Left wing pad goes to G5, right wing pad to G6.
   - Put four charged AA NiMH cells in, switch on, and run each motor. Touch both wings, and see the moon light up.
   - Switch off at once if anything smells, gets hot or buzzes without moving.

25. **Close the bottom door**
   - Tuck the wires in so that none is pinched. Drive both screws snug.
   - An adult opens this door to charge the cells in their charger.

26. **Check it before a child plays**
   - Drop it four times from 0.9 m onto a hard floor, with the cells in. Then do the pull, push and finger tests in docs/SAFETY.md. Nothing may come off, crack or open.
   - Have someone who knows electronics check the wiring and the battery.
   - Check the toy again every week, and stop using it if a part cracks.
