# Stompy dinosaur: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Stubby Phillips screwdriver for M2 screws, under 55 mm long, Small Phillips screwdriver for M2 screws, long, 2 mm hex key, long, Soldering iron, Wire strippers and cutters, Multimeter, Calipers, Computer and USB-C data cable.

## Before you start

1. **Pick a tough plastic**
   - Print the body, legs, feet, jaw, tail and door in tough PLA or PETG. Plain PLA can break into sharp pieces in a fall.

2. **Check the motors before you print**
   - Makers differ, so measure one: the case should be about 22.8 × 12.2 mm, and 32.2 mm across the ears.
   - The four leg motors need metal gears and about 0.2 N·m.
   - Print one leg first. The motor should slide in with no force. If it doesn't, change the motor or its size in the model before you print the rest.

3. **Cut the motor arms and center the motors**
   - On six long arms, cut 10.5 mm from the middle, and round the end.
   - Load the dinosaur's program by USB, plug in the motors and run centering. Throw out any that buzzes or sticks.
   - Don't turn a shaft by hand after this.

## Put it together

4. **Clean up the prints**
   - Pull out all supports, above all inside the body, the head and the legs.
   - Sand every sharp edge.

5. **Put a motor in each leg**
   - Press a cut-off arm into the slot on top of each leg.
   - Feed the ankle motor's plug up through the small hole at the back of the leg's neck, then push the motor in from below, shaft to the front. It should slide in with no force.

6. **Put the legs in the feet**
   - The feet differ: the straight-sided short edge goes to the inside.
   - Grease each foot's pin a little. Lower the leg into the foot just in front of the pin, then slide it back onto the pin.

7. **Fit the ankle caps**
   - Slide two nuts into each cap from its sides, and press a cut-off motor arm into its slot, pointing up.
   - Center the motors. Lower each cap onto the foot just in front of the leg, then slide it back: ring into the round seat, motor arm onto the shaft.
   - Drive two M3 × 16 mm locking screws from below. Pull hard on the foot. It must not come off.

8. **Fit the tail**
   - Slide four nuts outward into the slots inside the tail's room. Press a cut-off arm into the slot on top of the tail's root.
   - Center the tail motor and push its shaft into that arm. Grease the root a little.
   - Push the tail out through the back from inside, motor and all, until both sit in their rooms.

9. **Close the tail in**
   - Set the keeper in front of it, tongues into their slots, and drive four M3 × 12 mm locking screws.
   - Pull hard on the tail. It must not move out.
   - Stick the regulator and the motion sensor on the keeper with foam tape. The sensor may sit any way round: the program learns which way is up when it is switched on standing.

10. **Fit the power switch**
   - Use a switch rated 3 A or more. Solder a red lead of 150 mm to two neighboring lugs, and cover them with heat-shrink.
   - Set it on the floor of the body from inside, knob down through the slot. Drive two M2 × 5 mm screws from above, with a stubby screwdriver.
   - Push and pull the knob from below. The switch must not move.

11. **Fit the servo board**
   - Hold it across the two posts, plugs facing you. Drive four M2 × 6 mm screws.

12. **Solder the signal wires**
   - Use lead-free solder and fresh air.
   - Run 3V3, G, G2 (SDA) and G1 (SCL) from the brain to the motion sensor, and on to VCC, GND, SDA and SCL on the servo board. Use 3V3 here, not 5V.
   - Leave 250 mm leads on 5V, G and G7 for the light and on G5 for the pat pad.

13. **Put the fuse in the battery lead**
   - Work with no cells in the holder.
   - Cut the holder's own red lead 20 mm from the holder. Solder the 3 A fuse in there, before any plug, and cover it with heat-shrink.
   - Then fit the 2-pin plug to the ends of both leads.

14. **Solder the power wires**
   - Cover every joint with heat-shrink.
   - The red wire from the 2-pin plug goes to one switch lug. The other lug goes to VIN on the regulator, and to V+ on the servo board.
   - Black goes to GND on both.
   - VOUT goes through the diode to 5V on the brain, stripe toward the brain.
   - Two 100 kΩ resistors in a row from switched red to black: their middle goes to G8.
   - Cut the red wire of each of the six motors, and solder a 0.35 A fuse into it.

15. **Hang the legs in the back half**
   - Center both hip motors. Push each shaft into the arm on top of its leg, long end of the motor toward the heel.
   - Slide each leg with its motor into the back half from the front, rim above the floor. Lead the ankle wires over the rim to the middle.
   - Stick a 3 mm pad of soft foam on the front of both motors. The closed body then holds them.

16. **Fit the jaw motor and the two hubs**
   - Press an M3 nut into each hub, then a cut-off motor arm into one of them, pointing to the front.
   - Center the jaw motor and push its shaft into that arm. Lay both into the back half, wide rims in their grooves. Lay the other hub in on the other side.
   - The flat sides of both hubs should be level.

17. **Fit the crest**
   - Stick a strip of copper foil, 16 × 8 mm, to one wall inside the crest, and solder the pat pad's lead to it.
   - Stick the light under its rails with foam tape, facing up.
   - Slide the crest's wide foot into the groove from the front.

18. **Fit the eyes**
   - Slide an M3 nut into the side of each eye. Press the eye into its seat, sparkle at the upper left as you look at the face.
   - Drive an M3 × 10 mm locking screw into each from inside.
   - Push and pull hard on both. They must not move.

19. **Put the batteries' holder and the brain in the front half**
   - Push two nuts into the door posts from the middle outward.
   - Slide the holder in from behind, cells to the front, leads up. Keep every wire out from under it.
   - Slide the two upper body nuts into their slots beside the brain's room now, since the brain covers them.
   - Set the brain on its two ledges, speaker toward the small holes, USB socket down.

20. **Test it on the bench**
   - Plug left hip into 0, right hip into 1, left foot into 2, right foot into 3, jaw into 4 and tail into 5. Left means the dinosaur's own left.
   - Put four charged AA NiMH cells in, switch on, and run each motor. Always switch it on while it stands on its feet.
   - Hold one leg still for two minutes while it tries to move: its fuse should cut in, or the motor should stay cool enough to touch.
   - Switch off at once if anything smells or gets hot.

21. **Close the body**
   - Put the other six nuts into the front half. Drop two into the slots at the hips from above, and slide four outward from the middle.
   - Bring the halves together over the hip rims, the hubs and the crest. Check that no wire is caught. Drive eight M3 × 14 mm locking screws from the back.
   - Turn both legs gently by hand: they should move freely.

22. **Put the jaw on**
   - Slide the jaw's two arms over the flat sides of the hubs from the front.
   - Drive an M3 × 10 mm locking screw into each side. It should turn stiffly for its last turns.
   - Open the jaw by hand, slowly, and pull hard on it. It must not come off.

23. **Fit the belly door**
   - Push both M3 × 12 mm screws through the door from the front, and press a nylon holding washer onto each from behind. Undone screws should stay in the door.
   - Tuck the battery plug above the holder. No wire may lie between the cells and the door.
   - Close the door and drive both screws snug. An adult opens it to charge the cells in their charger.

24. **Check it before a child plays**
   - Switch it on standing, let it walk and lift it: every motor must stop at once.
   - Drop it four times from 0.9 m onto a hard floor, with the cells in. It must pass this before a child gets it.
   - Then do the pull, push and finger tests in docs/SAFETY.md, also on both legs, both feet, the jaw, the tail and the head. Nothing may come off, crack or open.
   - Have someone who knows electronics check the wiring and the battery.
   - Check the toy again every week, and stop using it if a part cracks. It isn't for sitting or standing on.
