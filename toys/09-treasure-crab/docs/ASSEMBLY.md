# Treasure crab: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Small Phillips screwdriver for M2 screws, long, 2 mm hex key, long, Soldering iron, Wire strippers and cutters, Multimeter, Calipers, Computer and USB-C data cable.

## Before you start

1. **Pick a tough plastic**
   - Print the body, face, claws, eyes and chest in tough PLA or PETG. Plain PLA can break into sharp pieces in a fall.
   - Print one claw and one hub first, to see that they fit.

2. **Check one motor before you print**
   - Makers differ, so measure one: the case should be about 22.8 × 12.2 mm, and 32.2 mm across the ears.
   - If yours differ, change the size in the model before you print the body.

3. **Cut the motor arms and center the motors**
   - On five long arms, cut 10.5 mm from the middle, and round the end.
   - Load the crab's program by USB, plug in the motors and run centering. Throw out any that buzzes or sticks.
   - Don't turn a shaft by hand after this.

## Put it together

4. **Clean up the prints**
   - Pull out all supports, above all inside the crab's body.
   - Sand every sharp edge, also on the chest.

5. **Fit the back button**
   - Slide three M3 nuts into the button from its hollow, outward, until the holes line up.
   - Set the button in its round frame, its wire through the small hole. Drive three M3 × 10 mm locking screws from inside. They should turn stiffly at the end.
   - Solder 5V, G and G7 leads to the light, and tape it into its seat below, facing up.

6. **Put a small fuse in each motor lead**
   - Cut only the red lead of each of the five motors, about 40 mm from its plug. Solder a 0.35 A resettable fuse in, and cover it with heat-shrink.
   - Test each on the table: run the motor, then hold its arm still. The fuse should cut it off within about a minute, but not while the arm swings freely. If it doesn't, try the next size.

7. **Close the eyes**
   - Lay the front half face down. Drop each eye in from behind, sparkle at the upper left as you look at the face.
   - Slide four M3 nuts in from the ends until the holes line up.
   - Put the back half on. Its two posts press on the eyes. Drive four M3 × 16 mm locking screws.
   - Push and pull hard on both eyes. Nothing may move.

8. **Hang the eyes in the body**
   - Turn the body upside down. Center the eye motor, and screw a cut-off arm onto its shaft so that it points down in the finished crab.
   - Slide four nuts into the slots beside both motor rooms. Lower the motor into the crab's left side, shaft toward the middle.
   - Then lower the eyes through the opening. The motor's arm drops into the slot in the left pin.
   - Put an eye cap on each side, and drive two M3 × 10 mm locking screws into each. Tilt the eyes gently by hand: they should move freely and not lift out.

9. **Fit the claw motors**
   - Center both motors to 30 degrees, half way.
   - Slide four M3 nuts into the slots round each motor room, two up and two down.
   - Slide each motor in from the front, long end toward the middle. Drive two M2 × 8 mm screws into each.
   - Lead the wires inside.

10. **Fit the claw hubs and the face**
   - Press an M3 nut into each hub, then a cut-off motor arm over it. Push the hubs onto the motor shafts.
   - Set the face over both hubs. It traps their rims. Drive eight M3 × 12 mm locking screws, four round each hub. The claws will hide them. They should turn stiffly at the end.

11. **Screw the claws on**
   - Run both claw motors to 0. Push the square end of each claw into its hub, so that the claw points up and out.
   - Drive an M3 × 12 mm locking screw into each. It should turn stiffly for its last few turns. If it doesn't, stop and use a new one.
   - Don't use liquid threadlocker, since it can crack PLA.

12. **Put the boards in the body**
   - Turn the body over. Slide six nuts into the posts.
   - Slide the brain into its dock at the front, speaker toward the small holes, USB socket toward you. Slide the servo board into the back rails, plugs facing in.

13. **Put the wheels together**
   - Press a cut-off motor arm into the slot of each.
   - Push each wheel onto its motor, and drive the motor's own small screw through the middle.
   - Spin each wheel motor by program, and set its trim so that it stands still at 0.

14. **Set the wheels in the bottom plate**
   - Slide both door nuts into their towers from the outer side. Hold each with a small drop of hot glue. The body's wall blocks them once it is closed.
   - Lower each motor with its wheel into its cradle. The motor's lower ear goes in its slot.
   - Lay a strap over each motor, with 1 mm of foam tape under it. Drive two M2 × 8 mm screws into each strap.
   - The wheel should turn freely, and must not come out from below.

15. **Fit the switch**
   - Use a switch rated 3 A or more. Solder a red lead of 150 mm to two neighboring lugs, and cover them with heat-shrink.
   - Drive two M2 × 5 mm screws from below. The knob should sit inside its recess.
   - Stick the regulator and the motion board down with foam tape. Any way round will do for the motion board.

16. **Make up the battery door**
   - Work with no cells in the holder.
   - Cut the holder's own red lead 20 mm from the holder. Solder the 3 A fuse in there, before any plug, and cover it with heat-shrink. Then fit the 2-pin plug to the ends of both leads.
   - Push both M3 × 12 mm screws through the door from below, and press a nylon holding washer onto each from above.
   - Tie the holder down with a cable tie through the two slots, over the holder and not over the cells. Keep every wire out from under it.

17. **Solder the wires**
   - Use lead-free solder and fresh air. Work with no cells in the holder. Cover every joint with heat-shrink.
   - The red wire from the 2-pin plug goes to one switch lug. The other lug goes to VIN on the regulator, and to V+ on the servo board. Black goes to GND on both.
   - VOUT goes through the diode to 5V on the brain, stripe toward the brain.
   - Two 100 kΩ resistors in a row from switched red to black: their middle goes to G8.
   - Run 3V3, G, G2 (SDA) and G1 (SCL) from the brain to VCC, GND, SDA and SCL on the servo board. Use 3V3 here, not 5V.
   - Run the same four wires on from the servo board to the motion board: 3V3 to VIN, G to GND, SDA to SDA, SCL to SCL. The wheels stay off without this board.
   - The back button's foil goes to G6, the light's data to G7.
   - Use the 2-pin plug for battery power and other kinds for the rest, so that they can't be swapped.

18. **Test it on the bench**
   - Plug left claw into 0, right claw into 1, eyes into 2, front wheel into 3 and back wheel into 4. Left means the crab's own left.
   - Put four charged AA NiMH cells in, switch on, and run each motor. Touch the back button, and see the light come on.
   - Hold one claw still for two minutes while it tries to move. Its small fuse should cut in, and its motor may get warm, but not too hot to touch.
   - Stand the crab level and switch it off and on, so that it learns which way is up.
   - Switch off at once if anything smells or gets hot.

19. **Close the crab**
   - Check that no wire is caught. Set the bottom plate in the body, and drive six M3 × 12 mm locking screws.
   - Lead the plug out through the battery opening, join it, and lay it beside the brain. Nothing may lie under the holder or the door.
   - Drive both door screws snug. An adult opens this door to charge the cells in their charger.

20. **Fill the treasure chest**
   - Load the chest's program into the radio board by USB first.
   - Slide both nuts into the posts from the side with the slot. Hold each with a small drop of hot glue. Two ribs on the bottom block them once it is closed. Stick the radio board to the back wall with foam tape.
   - Fit the switch, the two captive M3 × 12 mm screws and the tied-down holder to the chest's bottom as you did on the crab.
   - Solder a 0.5 A resettable fuse into the holder's own red lead, within 20 mm of the holder. Then go through the switch to 5V on the radio board. Black goes to GND.

21. **Close the treasure chest**
   - Put three AAA cells in and switch on. Say "find the treasure", and see whether the crab notices the chest.
   - Close the bottom with no wire under the holder, and drive both screws snug.

22. **Check both before a child plays**
   - Drop the crab and the chest four times each from 0.9 m onto a hard floor, with the cells in. They must pass this before a child gets them.
   - Then do the pull, push and finger tests in docs/SAFETY.md, also on both claws, the eyes, the back button, and both wheels. Nothing may come off, crack or open.
   - Send the crab off with "go left", then "dance crab", and lift it each time. Its wheels and claws must stop at once.
   - Have someone who knows electronics check the wiring and the batteries.
   - Check both again every week, and stop using them if a part cracks. The crab isn't for sitting or standing on.
