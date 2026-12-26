# Puppy trainer: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Phillips screwdrivers, small and medium, 2 mm hex key, Soldering iron, Wire strippers, Multimeter, Tweezers, Side cutters, 3.4 mm drill bit.

## Before you start

1. **Measure your motors first**
   - Do this before you print.
   - Use tough PLA or PETG for the body, head, ears and legs. Plain PLA can break into sharp pieces. An Ultimaker 1 without a heated bed may only manage tough PLA.
   - The legs need strong metal-gear motors (MG90S size, about 0.2 N·m). Plastic ones can't lift the puppy from a sit.
   - The design takes a motor as 22.8 × 12.2 mm with ears 32.2 mm across. If yours differs by more than 0.3 mm, change the design first.

2. **Print a leg and a tail pivot first**
   - Try a motor arm in each: it should press in with no play.
   - Both body halves, both head halves, the ears and the tail need supports. Pull every bit out.
   - Print the battery door solid. Smooth any sharp edge that a child could touch.

## Put it together

3. **Load the software and center the motors**
   - Load the puppy's program onto the brain by USB, as the software guide says.
   - Plug all seven motors into the servo board, sockets 0 to 6, and run centering. Throw out a motor that buzzes or sticks.
   - Mark each motor with its socket number. Don't turn a shaft by hand after this.

4. **Solder the power wires**
   - Work with no battery. Cover every joint with heat-shrink.
   - Cut the battery holder's own red lead 2 cm from the holder and solder the 3 A fuse into it there. The plug comes after the fuse, so no bare battery wire can be crushed.
   - Battery socket red → switch. The switch must be rated 3 A or more. The other switch lug goes to VIN on the Pololu S9V11F5 regulator (item 2836), and on to a red lead for the servo board's V+.
   - Battery black goes to GND on the regulator, and on to a black lead for the servo board.
   - VOUT → diode → 5V on the brain, with the diode's stripe toward the brain. GND goes to G.

5. **Give each motor its own fuse**
   - Cut the red wire of each motor halfway along and solder a 0.35 A resettable fuse into it. Cover it with heat-shrink.
   - Check each one on the table: let the motor swing freely, and the fuse must not cut out. Then hold the arm still with pliers: it must cut out within about a minute, and work again once it has cooled.

6. **Solder the signal wires**
   - From the brain, leave 3V3, G, G2 (SDA) and G1 (SCL) 120 mm long for the servo board.
   - Leave 350 mm on G5 for the pad in the head and 150 mm on G6 for the pad in the back. For the light in the tag, leave 5V, G and G7, each 150 mm long.
   - Solder the two 100 kΩ resistors in a row from battery plus, after the switch, to G. Their middle goes to G8.
   - Check with the meter that 5V and G aren't joined.
   - Only the battery has a 2-pin plug, and the signals use one 4-pin plug, so no two can be swapped.

7. **Fit the switch, regulator and motion board**
   - Start with the lower half of the body.
   - Stick the regulator and the motion board on the floor with foam tape. They go down in the middle, then sideways.
   - The switch goes in from below, with two M2 × 5 screws. It sits a little sunk, so it isn't knocked.

8. **Set the door's nuts**
   - Slide one M3 nut into the slot in the front block, from the front.
   - The back one goes down beside its block on edge, then sideways into its slot. Tweezers help.

9. **Put in the brain and the servo board**
   - The brain stands in its bed with its USB socket down, so you can reach it with the battery out.
   - The servo board slides down into its two grooves, sockets facing the tail.
   - Push the 4-pin plug on: 3V3 to VCC, G to GND, G2 to SDA, G1 to SCL.

10. **Light the tag**
   - Tape the light into the hollow in the back of the tag, facing out. Solder on 5V, G and G7.
   - Stand the tag in its groove at the front of the chest.

11. **Fit the arms to the legs**
   - Cut the long arm of four motor arms just past its fourth hole, about 13 mm from the middle, and smooth the end.
   - Press each one into the hollow in a leg's bearing. The teeth face the motor.

12. **Lay in the leg motors**
   - With each motor centered, press a leg onto it so the leg points straight down. Grease the bearing's rim a little.
   - Lay each motor and its leg together into the lower half. The rim drops into its groove, and the motor into its bed.
   - Front left is socket 0, front right 1, back left 2, back right 3. The brown wire goes on the GND row.

13. **Fit the head-tilting motor**
   - Take the upper half of the body. Push the four collar nuts into their pockets from inside.
   - The motor goes in from behind, shaft to the front, then up under the hook.
   - The keeper holds it up, with two M2 × 12 screws.

14. **Fit the tail**
   - Push two M3 nuts into the slots in the tail. Press a cut motor arm into the tail pivot.
   - Put the pivot up through the hole from inside, set the tail on it, and tighten two M3 × 20 screws from below.
   - The two M3 screws need a nylon patch, so wagging can't loosen them.

15. **Fit the tail motor**
   - Screw the motor into its bracket with two M2 × 8 screws.
   - With the motor centered and the tail straight back, push the bracket up so the shaft goes into the arm.
   - Four M2 × 12 screws hold it. This motor uses socket 6.

16. **Put on the neck**
   - Fit the nodding motor into the ball from the side, with two M2 × 8 screws. Its cable leaves through the neck.
   - Press a cut motor arm into the back of the neck. It needs no screw: the collar keeps the neck on.
   - With the tilt motor centered, push the neck on, straight up. The cable and the head's foil wire go through the slot into the body.

17. **Close the collar**
   - Put the two red halves round the neck. Four M3 × 16 screws with a nylon patch go into the nuts inside.
   - The neck should turn freely with no wobble. The nodding motor uses socket 4 and the tilting one socket 5.

18. **Fit the eyes, ears and nose**
   - Slide an M3 nut into each eye and each ear.
   - Press the eyes into their pockets from the front, white sparkle at the top. An M3 × 10 screw from inside the head pulls each one down onto its solid floor.
   - The ears are held the same way, with M3 × 12 screws. The nose needs no screw. Slide its square neck down into the slot in the lower half, flange inside. The upper half traps it later.
   - Use nylon-patch M3 screws here. Then push and pull hard on each one: nothing may move.

19. **Stick in the touch pads**
   - Press a 25 mm square of foil inside the top of the head, under the raised ring. That's the pat pad (G5).
   - Press a 20 × 10 mm strip inside the back, in the thin place just behind the neck. That's G6.
   - Solder a wire to each one before you stick it down. Leave slack for the nodding.

20. **Close the head**
   - Slide four M3 nuts into the upper half: two from inside and two from the back. Press a cut motor arm onto the centered nodding motor, pointing straight back.
   - With the power off, turn that arm slowly by hand until it points up. Bring the lower half in from the front, with its open side facing the neck, so the arm and the pin lie in their hollows. Swing it down until it's level.
   - Lower the upper half on. Four M3 × 16 screws with a nylon patch go in from below, so shaking can't loosen them. For the two at the back, tip the nose right up so a long key passes the chest.

21. **Close the body**
   - Slide four M3 nuts into the posts of the upper half. Plug every motor in and tuck the wires clear of the legs.
   - Lay the soft foam on top of the brain and the servo board, so they can't rise.
   - Lower the upper half on. No wire may be pinched. Four M3 × 30 screws with a nylon patch go in from below.
   - Swing each leg by hand, slowly: it should turn freely.

22. **Fit the battery and the door**
   - Push an M3 × 20 screw through each hole in the door, then press a nylon washer onto it from inside, about 5 mm above the plastic. The screws now stay in the door.
   - Put four charged AA cells in the holder, all the right way round. Plug it in and lay it on the door.
   - Tuck the plug into the free space beside the holder. No wire may lie under the holder or the door.
   - Close the door and tighten both screws.

23. **Check it before a child has it**
   - Do every pull, push, drop and finger test in docs/SAFETY.md. Press hard on the battery door too: it mustn't give.
   - Then drop the puppy four times from 0.9 m onto a hard floor with the cells in, each time a different way up. Nothing may come loose or crack, and the door must stay shut.
   - Open the door and shake it. Both screws should stay in it.
   - Pull hard on the head, each leg, the tail, ears, eyes and nose, about as hard as lifting 7 kg.
   - Hold one leg still for two minutes while the puppy tries to walk. Its fuse must cut out, and the plastic must stay hard.
   - Run every trick. No wire may rub, and no gap may close on a finger.
   - Have someone who knows electronics check the wiring. The puppy isn't for sitting or standing on. Play on the floor, not on a table. Keep it out of hot cars: PLA goes soft.
