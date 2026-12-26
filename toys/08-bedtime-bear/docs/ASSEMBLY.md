# Bedtime bear: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Phillips screwdrivers, small and medium, 2 mm hex key, Soldering iron, Wire strippers, Multimeter, Tweezers, Long-nose pliers, 2.7 mm and 3.4 mm drill bits.

## Before you start

1. **Measure your servo first**
   - Do this before you print.
   - Tough PLA or PETG is better than plain PLA for the body, door and head shells, if your printer can use it. An Ultimaker 1 without a heated bed may only manage tough PLA.
   - This design takes the servo as 22.8 × 12.2 mm, 22.5 mm tall without its shaft, with ears 32.2 mm across. Its horn sits 29 to 30.5 mm above the base.
   - If yours differs by more than 0.3 mm, change the design first.

2. **Print the small working parts first**
   - Print the crank, the pusher and the pivot bush. The crank's pin should slide freely in the pusher's slot, and an M3 locknut should fit the bush.
   - The two head shells need supports, inside only. Pull every bit of support out.
   - Smooth any sharp edge that a child could touch.

## Put it together

3. **Load the software and center the servos**
   - Load the bear's program onto the brain by USB, as the software guide says.
   - Plug both servos into the servo board and run centering. Throw out a servo that buzzes or sticks.
   - Don't turn a shaft by hand after this.

4. **Solder the power wires**
   - Work with no battery. Cover every joint with heat-shrink.
   - Put a small resettable fuse, about 0.35 A hold, into the red lead of each motor.
   - Solder the 1.5 A fuse into the holder's own red lead, within 2 cm of the holder and before any plug. From there: plug → switch. The other switch lug goes to VIN on the Pololu S9V11F5 regulator (item 2836), and on to a red lead for the servo board's V+.
   - Battery black goes to GND on the regulator, and on to a black lead for the servo board.
   - VOUT → diode → 5V on the brain, with the diode's stripe toward the brain. GND goes to G.

5. **Solder the signal wires**
   - From the brain, leave 3V3, G, G2 (SDA) and G1 (SCL) 150 mm long for the servo board.
   - Leave 250 mm on G5 for the right paw and on G6 for the left. For the light, leave 5V, G and G7, each 250 mm long.
   - Solder the two 100 kΩ resistors in a row from battery plus, after the switch, to G. Their middle goes to G8.
   - Check with the meter that 5V and G aren't joined.
   - Only the battery has a 2-pin plug. The 5 V wires are soldered or screwed down, and the signals use one 4-pin plug, so no two can be swapped.

6. **Fit the switch and the servo board**
   - Start with the back of the body.
   - The switch sits on the floor with its lever in the slot. Two countersunk screws come up from below into M2 nuts.
   - The servo board goes in through the door opening and slides sideways onto its posts. Two M2 screws hold its inner edge.
   - Stick the regulator on with foam tape.

7. **Set seven nuts**
   - Press three M3 nuts into the six-sided pockets in the front of the spine. A dab of glue keeps them there.
   - Slide four more into the posts of the front half, and hold them with a bit of tape.

8. **Fit the paw pads**
   - Stick a foil disc into each pad's hollow and solder a thin wire to it.
   - Push the pads into the feet from inside. Three M2 screws hold each.
   - Tape the wires along the legs.

9. **Light the heart**
   - Push the heart into the tummy panel from behind and fix it with two M2 screws.
   - Tape the light into the hollow behind it, facing out. Solder on 5V, G and G7.

10. **Build the breathing motor**
   - Lay the single-arm horn in the crank. With the servo at its 0° position, press them on so the crank leans 20° toward the back, and fix the center screw.
   - Slide the crank's pin into the pusher's slot. Grease it lightly.

11. **Put in the breathing motor**
   - Lower it into the back of the body through the door opening. The pusher goes through its guide, and the servo's ears drop into the two slotted blocks.
   - Two M3 × 8 screws with wide washers hold it. Plug it into socket 0, brown wire on the GND row.

12. **Join the tummy to the pusher**
   - Hold the tummy panel against the pusher's front end. An M3 × 12 screw goes down the pusher's tunnel from the back.
   - Run the breathing test. The panel should glide about 6 mm out and back.

13. **Close the body**
   - Pass the wires from the paws and the light through to the back. Bring the front half on over the tummy panel. No wire may be pinched.
   - Four M3 × 12 screws go in through the door opening.

14. **Hang the head frame on the neck**
   - Grease the round bearing lightly. Hold the frame in front of the neck, a little to the side, then slide its big hole over the bearing.
   - Push the bush in from the other side. An M3 × 16 screw goes out through it from inside the empty motor pocket, into a locknut.
   - Stop when the frame turns freely with no wobble.

15. **Fit the head's motor**
   - Lay the servo in from behind, shaft to the bear's left, with its cable down the channel in the neck.
   - Two M3 × 8 screws with wide washers hold its ears.
   - With the servo centered and the frame upright, press on the two-arm horn. Fix it with its center screw and two M2 screws.

16. **Make the face**
   - Push the muzzle into the front of the head from inside. Then push in the dark piece, which carries both eyes and the nose.
   - Three M2 screws hold it. Its two thick pads will rest on the head frame, so pushed eyes can't sink in.
   - Push and pull hard on both eyes, the nose and the muzzle: nothing may move.

17. **Close the head**
   - Bring the back of the head onto the frame from behind. Two M3 × 12 screws go in from the front.
   - Add the front of the head, then three M3 × 40 screws from behind.
   - Nod the head by hand, slowly. It should move freely and stop by itself about 13° down and 9° up. The back is printed solid, so the head should nearly balance.

18. **Put the head on**
   - Lay the snood on the shoulders with its low side at the front, on two dabs of glue.
   - Feed the head's cable down through the hole, then lower the neck in behind the spine.
   - Three M3 × 16 screws hold it, through the door opening. Plug the servo into socket 1, brown wire on the GND row.
   - Use the screws with a nylon patch here, so nodding can't work them loose.

19. **Put in the brain**
   - Slide the brain into its box with the speaker side facing out, toward the back, and its USB socket down.
   - Foam tape holds it on its shelf.
   - Connect the servo board: 3V3 to VCC, G to GND, G2 to SDA, G1 to SCL.

20. **Fit the battery and the door**
   - Put an M3 × 20 screw through each corner of the door, and turn a locknut onto it from inside until 3.5 mm of gap is left. The screws now stay in the door.
   - Screw the battery box to the two rails. Put in four charged AA cells, all the right way round, and plug it in.
   - Slide a nut into each door pillar. Hook the door in at the bottom, tilt it shut, and tighten both screws.

21. **Check it before a child has it**
   - Do every pull, push, drop and finger test in docs/SAFETY.md. Push the tail in hard, too: the door mustn't give.
   - Then drop the bear four times from 0.9 m onto a hard floor with the cells in, each time a different way up. Nothing may come loose or crack, and the door must stay shut.
   - Open the door and shake it. Both screws should stay in it.
   - Let the bear run for 15 minutes. The back shouldn't get more than slightly warm.
   - With the head right down, there should be room for a finger under the muzzle, about 13 mm.
   - Have someone who knows electronics check the wiring. The bear belongs on the bedside table, not in the bed. Keep it out of hot cars: PLA goes soft.
