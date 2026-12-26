# Simon Says robot: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Small Phillips screwdriver for M2 screws, long, 2 mm hex key, long, Soldering iron, Wire strippers and cutters, Multimeter, Calipers, Computer and USB-C data cable.

## Before you start

1. **Pick a tough plastic**
   - Print the body, head, arms and base in tough PLA or PETG. Plain PLA can break into sharp pieces in a fall.
   - Print one arm and one hub first, to see that they fit.

2. **Check one motor before you print**
   - Makers differ, so measure one: the case should be about 22.8 × 12.2 mm, and 32.2 mm across the ears.
   - Print just the back half of the body. The motors should drop in with no force.
   - If they don't, change the motor or its size in the model before you print the rest.

3. **Cut the motor arms and center the motors**
   - On four long arms, cut 10.5 mm from the middle, and round the end.
   - Load the robot's program by USB, plug in the motors and run centering. Throw out any that buzzes or sticks.
   - Don't turn a shaft by hand after this.

## Put it together

4. **Clean up the prints**
   - Pull out all supports, above all inside the head and the body.
   - Sand every sharp edge.

5. **Put the boards in the base**
   - Turn the base over. Push both door nuts into the posts from the inside.
   - Slide the brain into its dock at the front, USB socket toward the door, speaker toward the small holes. Slide the servo board into the back rails, plugs facing in.

6. **Solder the signal wires**
   - Use lead-free solder and fresh air.
   - Run 3V3, G, G2 (SDA) and G1 (SCL) from the brain to VCC, GND, SDA and SCL on the servo board. Use 3V3 here, not 5V.
   - Leave long leads on 5V, G, G2 and G1 for the camera, with a 4-pin plug. Leave leads on 5V, G and G7 for the light and on G5 for the touch button, with a 5-pin plug.

7. **Fit the switch in the door**
   - Use a switch rated 3 A or more. Solder a red lead of 150 mm to two neighboring lugs, and cover them with heat-shrink.
   - Drive two M2 × 5 mm screws. The knob should sit inside its recess.

8. **Put the fuse in the battery lead**
   - Work with no cells in the holder.
   - Cut the holder's own red lead 20 mm from the holder. Solder the 1.5 A fuse in there, before any plug, and cover it with heat-shrink.
   - Then fit the 2-pin plug to the ends of both leads.

9. **Tie down the battery holder**
   - Stick the regulator down with foam tape.
   - Pass a cable tie up through the two slots and over the holder, not over the cells, so that they can still come out. Trim it flush.
   - Keep every wire out from under the holder.

10. **Keep the door screws in the door**
   - Push both M3 × 12 mm screws through from below, and press a nylon holding washer onto each from above.
   - Undone screws should stay in the door.

11. **Solder the power wires**
   - Work with no cells in the holder. Cover every joint with heat-shrink.
   - The red wire from the 2-pin plug goes to one switch lug. The other lug goes to VIN on the regulator, and to V+ on the servo board.
   - Black goes to GND on both.
   - VOUT goes through the diode to 5V on the brain, stripe toward the brain.
   - Two 100 kΩ resistors in a row from switched red to black: their middle goes to G8.
   - Use the 2-pin plug for battery power and the 3-pin plug for 5 V and G8, so that they can't be swapped.

12. **Screw the waist plate to the base**
   - Drop four M3 nuts into the plate from above. Press a cut-off motor arm into its slot.
   - Set the plate on the base, wire slots lined up, and drive four M3 × 14 mm locking screws from below. They should turn stiffly at the end.

13. **Drop in the eyes**
   - Lay the head's front half face down. Drop each eye in from behind, flat edge down, sparkle at the upper left as you look at the face.
   - Push each one from the front to feel its wide rim seat behind the face.

14. **Put the camera in**
   - Load the camera's program by USB first.
   - Solder a 4-wire lead to it: 5V, G, G2 (SDA) and G1 (SCL). Push it in from behind, lens in the nose, ports up.
   - Lead its wire down behind it.

15. **Lay in the top button**
   - Hold the button's stem in its half-round seat at the top of the back half, wide foot inside. Closing the head traps it.

16. **Close the head round the neck**
   - Press a cut-off arm into the slot under the neck. Slide four nuts into the head's front half, from the room inside outward.
   - Lead the camera wire down through the neck. Bring both halves together round the neck, its small key at the back. The two posts inside press on the eyes. Drive four M3 × 16 mm locking screws.
   - Pull hard on the neck, both eyes and the top button. Nothing may move.

17. **Fit the chest light**
   - Slide three M3 nuts into the light cover from its hollow, outward, until the holes line up.
   - Lead the pad's wire through its small hole. Set the cover in its round frame, and drive three M3 × 10 mm locking screws from inside. They should turn stiffly at the end.
   - Solder 5V, G and G7 leads to the light, press it into its seat facing out, and hold it with a strip of tape.
   - Push and pull hard on the cover. It must not move.

18. **Put a small fuse in each motor lead**
   - Cut only the red lead of each of the four motors, about 40 mm from its plug. Solder a 0.35 A resettable fuse in, and cover it with heat-shrink.
   - Test each on the table: run the motor, then hold its arm still. The fuse should cut it off within about a minute, but not while the arm swings freely. If it doesn't, try the next size.

19. **Fit the arm motors**
   - Center both motors to 0 of the arms first. Slide each in from the front, long end toward the middle. Drive two M2 × 8 mm screws into each.
   - Lead the wires to the middle.

20. **Fit the shoulder hubs**
   - Press an M3 nut into each hub, then a cut-off motor arm over it.
   - Push the hubs onto the motor shafts, square holes level.

21. **Set the head and the waist in the back half**
   - Center the neck and waist motors. Push the neck motor's shaft into the neck's arm, and slide both into the back half from the front. The rim goes in its groove.
   - Do the same with the waist motor and the base.
   - Stick a 2 mm pad of foam tape on the front of both motor cases, so that the closed body holds them.
   - Lead all wires down through the slots in the waist plate.

22. **Close the body**
   - Put six nuts into the front half: slide each outward from the middle until its hole lines up.
   - Bring the halves together over both rims and the hubs. Check that no wire is caught. Drive six M3 × 14 mm locking screws from the back.
   - Turn the head and the body gently by hand: they should move freely and not lift.

23. **Screw the arms on**
   - Push the square end of each arm into its hub, hand down.
   - Drive an M3 × 12 mm locking screw into each. It should turn stiffly for its last few turns. If it doesn't, stop and use a new one.
   - Don't use liquid threadlocker, since it can crack PLA.

24. **Test it on the bench**
   - Plug left arm into 0, right arm into 1, head into 2 and waist into 3. Left means the robot's own left.
   - Put four charged AA NiMH cells in, switch on, and run each motor. Touch the chest, and see the light come on.
   - Hold one arm still for two minutes while it tries to move. Its small fuse should cut in, and its motor may get warm, but not too hot to touch.
   - Switch off at once if anything smells or gets hot.

25. **Close the bottom door**
   - Lay the plug and the wires in the empty space above the batteries. Nothing may lie under the holder or the door.
   - Drive both screws snug.
   - An adult opens this door to charge the cells in their charger.

26. **Check it before a child plays**
   - Drop it four times from 0.9 m onto a hard floor, with the cells in. It must pass this before a child gets it.
   - Then do the pull, push and finger tests in docs/SAFETY.md, also on the head, both arms, both eyes, the top button and the chest light. Nothing may come off, crack or open.
   - Have someone who knows electronics check the wiring and the battery.
   - Check the toy again every week, and stop using it if a part cracks. It isn't for sitting or standing on.
