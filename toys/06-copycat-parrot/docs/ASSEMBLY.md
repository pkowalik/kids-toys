# Copycat parrot: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Small Phillips screwdriver for M2 screws, 2 mm hex key, long, Soldering iron, Wire strippers and cutters, Multimeter, Tweezers, Calipers, Computer and USB-C data cable.

## Before you start

1. **Check one motor before you print**
   - Makers differ, so measure one: the case should be about 22.8 × 12.2 mm, and 32.2 mm across the ears.
   - Print just the motor plate. The motor should drop in with no force.
   - If it doesn't, change the motor or its size in the model before you print the rest.

2. **Cut the motor arms and center the motors**
   - Cut three long arms just past the hole at 11 mm from the middle. Cut the beak's arm just past the hole at about 7 mm. Round the ends.
   - Load the parrot's program by USB, plug in the motors and run centering. Throw out any that buzzes or sticks.
   - Don't turn a shaft by hand after this.

## Put it together

3. **Clean up the prints**
   - Pull out every support, also inside the head, the body and the neck's wire channel.
   - Sand anything sharp. Every moving part must turn in its seat with no force.

4. **Bolt the light window and feet to the base**
   - Work through the open bottom. Lay the window against the inside of the front hole, and drive two M2 × 6 mm screws with a short bit.
   - Set the feet on top and drive four M2 × 8 mm screws from inside.

5. **Set the door's nuts in the base**
   - Push an M3 nut into each of the three slots by the door posts.
   - Look down the hole: the nut must sit in line. A tiny drop of super glue at its edge keeps it there.

6. **Put the boards in the base**
   - Screw the servo board to its wall with four M2 × 6 mm screws, plugs facing in.
   - Slide the brain in behind the small holes, with its microphone and speaker side against them. The door holds it up later.

7. **Solder the signal wires**
   - From the brain run 3V3, G, G2 (SDA) and G1 (SCL) to VCC, GND, SDA and SCL on the servo board. Use 3V3 here, not 5V.
   - Run 5V, G and G7 to the light, about 120 mm long.
   - Leave loose leads on G5 (450 mm, for the head) and G6 (300 mm, for the tummy).

8. **Fit the switch in the door**
   - Solder a red lead of 150 mm to two neighboring lugs, and cover them with heat-shrink.
   - Drive its two M2 × 4 mm screws.

9. **Fix the battery holder to the door**
   - Stick the regulator down with foam tape.
   - Set the holder inside its fence, and stick it down with foam tape too, so that the cells can still come out.

10. **Keep the door screws in the door**
   - Push three M3 × 12 mm screws through the door from below, and roll a small O-ring onto each from above, right down to the door.
   - Undone screws should now stay in the door. Replace a ring that slips off by itself.

11. **Solder the power wires**
   - Work with no cells in the holder. Cover every joint with heat-shrink.
   - Holder red goes to the 1.5 A fuse, then the switch. The other lug goes to VIN on the regulator, and to V+ on the servo board.
   - Holder black goes to GND on the regulator and on the servo board.
   - Every motor's red wire gets its own 0.35 A fuse before its plug, so that a jammed motor can't overheat.\nVOUT goes through the diode to 5V on the brain, stripe toward the brain.
   - Two 100 kΩ resistors in a row from switched red to black: their middle goes to G8.
   - Use one kind of plug for battery power and another for 5 V, so that they can't be swapped.

12. **Mount the leaning motor**
   - With the motor centered, press its cut-off arm on, pointing straight down, and fit the small screw.
   - Put the motor through its plate from behind, and drive two M2 × 5 mm screws. Bolt the plate into the back half with four M3 × 12 mm screws, which cut their own thread. Go slowly.

13. **Screw in the eyes**
   - The yellow tip of the upper beak is printed on the face already.
   - Set each eye in its round seat from outside, sparkle at the top, right down to the floor.
   - Turn it until its two holes line up, and drive two M2 × 10 mm screws from the flat side of the face.
   - Push and pull each eye hard. It must not move.

14. **Bolt on the crest**
   - Push an M3 nut into each slot in the side of the crest.
   - Hold the crest on the back half of the head, and drive two M3 × 10 mm screws with nylon patches from inside.
   - Pull hard. It must not move.

15. **Fit the lower beak and its motor**
   - Slide the lower beak into the face from behind, until both its pins sit in their round seats. It should swing freely, and stop by itself after a small gap of about 2 mm.
   - With the motor centered to 0, press on its short arm, pointing straight forward, and fit the small screw. Slide the motor in behind the beak: its arm goes into the slot of the beak.
   - Run it: the beak should open about 2 mm and no more.

16. **Put the nodding motor on the neck**
   - Press the cut-off arm on, pointing straight down, and fit the small screw. Push the arm into the round disc of the neck.
   - Feed both head motor leads and the G5 lead down the channel in the neck.

17. **Close the head around the neck**
   - Stick 25 × 25 mm of copper foil inside the thin spot at the top front, and solder the G5 lead to it.
   - Put a nut in each of the four slots. Bring both halves together over the neck, and leave a small loop of slack in the wires. The two fingers of the back half reach behind the beak's pins.
   - Drive four M3 × 20 mm screws. Nod the head gently: it must move freely.

18. **Make the tummy pad**
   - Stick 25 × 25 mm of copper foil inside the thin spot of the belly, and solder the G6 lead to it.
   - Put a nut in each of the four slots.

19. **Join the wing motor and its yoke**
   - Push an M3 nut deep into the inner end of each hub of the yoke.
   - With the motor centered to 0, press on the cut-off arm and fit its screw. Push the arm into the yoke.
   - Slide both into the front half of the body from its flat side.

20. **Join the back half and the post**
   - Slide a nut into each of the four slots in the post.
   - Push the post onto the motor arm in the back half. Lay the neck's square foot in its pocket.
   - Lead all wires down beside the post, and leave slack where the bird leans.

21. **Test it on the bench**
   - Join the wires of the open bird and the base. Plug nod into 0, beak into 1, wings into 2 and sway into 3. Put four charged AA NiMH cells in.
   - Switch on and run each motor. Touch both foil pads, and see the glow.
   - Switch off at once if anything smells, gets hot or buzzes without moving.

22. **Close the body**
   - Tuck the wires away from the yoke and the post.
   - Bring the front half on, and drive four M3 × 20 mm screws from behind.
   - Lean the bird by hand, slowly: it should not rub.

23. **Screw the wings on**
   - Push each wing's square end into the yoke, tip pointing down and back. Drive one M3 × 16 mm screw with a nylon patch in each.
   - Move one wing: the other should follow.

24. **Bolt the parrot into the base**
   - Lead the wires in first, then lower the bird's post through the top of the base.
   - Drive four M3 × 12 mm screws with nylon patches from below. They carry the whole bird, so tighten them well.

25. **Close the bottom door**
   - Drive all three screws snug. They stay in the door when it opens. An adult opens this door to take the cells out and charge them.

26. **Check it before a child plays**
   - Do every pull, push and finger test in docs/SAFETY.md. Drop it four times from 0.9 m with the cells in. Nothing may crack or come off.
   - Feel for pinching spots, above all under the beak, and for warm places.
   - Have someone who knows electronics check the wiring and the battery. Check the toy again every week, and stop using it if a part cracks.
