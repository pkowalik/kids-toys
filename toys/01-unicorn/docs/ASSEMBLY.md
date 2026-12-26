# Unicorn: assembly

Wire and test the electronics on the table first: see [WIRING](../../../docs/WIRING.md) and [SETUP](../../../docs/SETUP.md). When it is done, do the checks in [SAFETY](../../../docs/SAFETY.md) before a child plays with it.

> **Status:** nobody has built one yet. These steps come from the 3D model. If something doesn't fit, please open an issue.

**Tools:** Small Phillips screwdriver for M2 screws, Offset (right-angle) and stubby screwdrivers for M2 screws, 2 mm hex key, long, Soldering iron, Wire strippers and cutters, Multimeter, Tweezers, Calipers, Computer and USB-C data cable.

## Before you start

1. **Check one servo before you print**
   - Makers differ, so measure one: the case should be about 22.8 × 12.2 mm, and 32.2 mm across the ears.
   - Then print just one thigh and one thigh lid. Two servos should drop in and the lid should close flat.
   - If they don't, change the servo or the size in the model before you print the rest.

2. **Load the software and center the servos**
   - Load the unicorn's program onto the brain by USB, as the software guide says.
   - On the bench, plug each of the 12 servos into the servo board and run centering. Throw out any that buzzes or sticks.
   - Don't turn a shaft by hand after this. Push an arm on only where a step says to.

3. **Label the twelve servo leads**
   - Channels: 0 front left hip, 1 front left knee, 2 front right hip, 3 front right knee, 4 back left hip, 5 back left knee, 6 back right hip, 7 back right knee, 8 nod, 9 turn, 10 ears, 11 tail.
   - Left and right are the unicorn's own.
   - Wrap a numbered bit of tape near each plug.

## Put it together

4. **Clean up the prints**
   - Remove brims and any stringing.
   - Run a fingertip over every outside edge, and sand anything sharp.
   - Turn each joint dry before you add motors. It should move freely.

5. **Set the door nuts and screws**
   - Push an M3 nut into each pocket in the floor, from inside. A drop of super glue at its edge keeps it there.
   - Keep glue out of the threads, and let it dry.
   - Put the two M3 × 14 mm screws through the battery door. On the inside, wind an M3 lock nut down each one until it just touches, then back half a turn. The screw must turn freely but not fall out: a loose screw is a choking hazard.

6. **Screw in the power switch**
   - Solder a red lead of 120 mm to each of two neighboring lugs, and cover them with heat-shrink.
   - Feed the leads in from below, then the switch, and drive its two M2 × 4 mm screws.
   - The knob should sit inside its recess.

7. **Give every motor its own fuse**
   - Do this before the motors go in. On all twelve motors, cut only the red wire, about 3 cm from the plug, and solder a 0.35 A fuse in line. Cover it with heat-shrink.
   - Check one on the bench first: feed the motor 5 V and hold its arm still with pliers. The fuse should cut the power within about a minute, and the motor should stay below 55 °C. If it cuts out while the arm moves freely, use the next size up.

8. **Lay the servos in the thighs**
   - Do each step for all four legs. They're the same.
   - Put the hip servo at the top and the knee servo at the bottom, both shafts toward the open side, at the outer ends.
   - Lead both cables along the channel to the slot near the hip.

9. **Close the thighs**
   - Pull both cables out through the slot in the lid.
   - The lid must lie flat with no cable under it. Drive four M2 × 8 mm screws. Stop when they're snug, since plastic threads strip easily.

10. **Join the lower legs at the knee**
   - Put a smear of grease on the thigh's round stub.
   - Set the stub in the outer half and bring the inner half over the servo's shaft. Drive two M3 × 20 mm screws.
   - The knee should swing with no scraping. If it's tight, loosen the screws a little and find the high spot.

11. **Fix the knee arms**
   - Hold the leg straight. Drop a servo arm into its slot in the inner half and press it onto the shaft.
   - If it won't line up, lift it off and try the next tooth. Don't twist the shaft.
   - Add its screw, the kind with a nylon patch on the thread. Try the thread in the shaft by hand first. The patch should keep it from working loose, so don't use it twice.

12. **Cover the knees**
   - Put a cap on each side of every knee, with two M2 × 5 mm countersunk screws each.
   - The screw heads should sit flush.

13. **Fit the hooves**
   - Slide each hoof up over the leg, long side forward and back.
   - Lay the rubber ring in its groove, then the sole. Two M3 × 14 mm screws hold all three.
   - Pull hard on the ring. It mustn't come out.

14. **Cut six servo arms short**
   - Snip six long servo arms to 13.5 mm overall and file the ends smooth. Wear glasses, since the pieces fly off.
   - Four are for the hips, one for the head and one for the left ear.

15. **Put the legs on the body**
   - Work with one leg at a time. Its three screw holes should show in the three curved slots.
   - Thread the two plugs through the curved slot beside the hip, one at a time.
   - Then push the leg in until its shaft shows inside the body.
   - Each leg goes where its labels say.

16. **Fix the hip arms from inside**
   - Stand the leg straight down. From inside, drop a servo arm into its slot, press it onto the shaft and add its locking screw.
   - Fit both left legs first: the screwdriver reaches across through the empty holes on the right. Use a stubby or offset one for the right legs.
   - Swing each leg gently 20° both ways by hand, very slowly. The cable should slide in its slot and not pinch.

17. **Lock the legs on**
   - A hip keeper goes on the inside of each hip. Push its three posts out through the curved slots until they touch the thigh. The open side of its ring faces the cables.
   - Drive three M3 × 14 mm screws through it into the thigh with the short end of the hex key.
   - Swing the leg. It should move freely, with no more than a hair of play. Then pull it hard, straight out and down.

18. **Tape in the brain and the regulator**
   - Press the brain into its fence at the chest, with the USB socket toward the battery. Its speaker and microphone side should face the small holes in the chest.
   - Use foam tape under the brain and the regulator.
   - Push hard for ten seconds. Nothing should rattle.

19. **Solder the power wires**
   - Work with no battery. Cover every joint with heat-shrink.
   - First cut the holder's own red lead 2 cm from the holder and solder the 3 A fuse in line, before the plug. Then solder the plug on.
   - Battery socket red → switch, which must be rated for 3 A or more. The other switch lug goes to VIN on the regulator, and on to a red lead for the servo board's V+.
   - Battery black goes to GND on the regulator, and on to a black lead for the servo board.
   - VOUT → diode → 5V on the brain, with the diode's stripe toward the brain. GND goes to G.

20. **Solder the signal wires**
   - From the brain, run 3V3, G, G2 (SDA) and G1 (SCL) to the motion sensor, and leave a second set 150 mm long for the servo board.
   - Use 3V3 here, not 5V.
   - Leave a 200 mm lead on G5 for the back's touch pad and a 300 mm one on G6 for the neck's. For the light, leave 5V, G and G7, each 400 mm long.
   - Solder two 100 kΩ resistors in a row from battery plus, after the switch, to G. Their middle goes to G8, which reads the battery.
   - Check with the meter that 5V and G aren't joined.

21. **Tape in the motion sensor**
   - Use foam tape. It sits on the floor at the unicorn's right rear, clear of the hip keeper.

22. **Start the neck**
   - Glue an M3 nut into its pocket in the deep half, as you did for the door.
   - Stick a strip of copper foil on the thin spot inside, and solder the G6 lead to it.

23. **Put the servos in the neck**
   - The nod servo lies at the bottom with its shaft toward you. The turn servo stands at the top with its shaft up.
   - First press a thin M3 nut into each of the head collar's six pockets, with a drop of glue on its outside. Then set the collar over the turn servo, wide rim down, and slide both in from the side together.
   - Both cables go down and out of the bottom opening.

24. **Close the neck**
   - Check that no cable crosses a post. Fit the shallow half and drive four M3 × 16 mm screws.

25. **Set the neck in the chest**
   - Feed the neck's cables into the body, then lower the neck between the two cheeks until its shaft meets the hole on the left.
   - On the right, grease the pivot's stub, push it in and drive an M3 × 12 mm screw into the nut.
   - The neck should still nod freely.

26. **Fix the nod arm and its cap**
   - Lean the neck forward by about 20°, as drawn. Press the servo arm onto the shaft in its slot, and add its locking screw.
   - Cover it with a cap and two M2 × 5 mm countersunk screws.

27. **Fit the eyes**
   - Work on the empty head, before anything else goes in.
   - Set each eye in its round seat and drive two M2 × 10 mm countersunk screws from outside. Their bright heads are the sparkle.
   - Push each eye hard with your thumb, then tug it. It mustn't move or crack.

28. **Add the light**
   - Solder the three long wires to the light: 5V, G and DIN. Feed them down the round post and out of its side hole, then press the light into its seat.

29. **Press an arm into the left ear**
   - Press one short arm into the slot under the left ear, with its hub down.

30. **Put the head on the neck**
   - Feed the light's wires through the curved slot in the head's floor, down the neck and into the body. Leave enough slack for the head to turn 45° each way.
   - Lower the head, facing forward. Turn the collar until its eight holes line up with those in the head's floor. Drive four M3 × 12 mm screws, two M3 × 8 mm countersunk ones on the left, and two M3 × 5 mm countersunk ones at the back. Tighten them in turn. They hold the head on.
   - Drop a short servo arm into its slot, onto the shaft, and add the small screw that came with the servo.
   - Pull the head up hard, and tip it each way. It must stay on.

31. **Add the ear servo**
   - Feed the ear servo's lead down the same curved slot. Add an extension if the lead is short.
   - Set the servo on its two blocks and drive two M2 × 6 mm screws. It covers three of the collar's screws.

32. **Fit the ears**
   - Press the left ear onto the servo with its hollow facing forward.
   - Grease the pin and set the right ear on it so the teeth mesh and it faces forward too.
   - Push one ear gently. Both should turn, in opposite ways.

33. **Close the head over the horn**
   - Stand the spring in its seat and the horn on top of it.
   - Bring the head top straight down over the horn and ears. It holds all three in.
   - Push the horn sideways. It should tip and come back.

34. **Screw the head top on from below**
   - Four M2 × 8 mm screws go up through the deep holes in the head's floor.
   - The back two are over the neck: turn the head slowly to one side by hand to reach one, then to the other side.
   - Pull up on the horn and both ears. Nothing should come out.

35. **Screw on the hair**
   - The neck mane falls over the unicorn's left side and hides two neck screws. Drive two M2 × 10 mm screws through its sunk holes from behind.
   - The head mane goes behind the ears, with two M2 × 10 mm screws. The forelock goes in front of the horn, with two M2 × 8 mm screws from above.
   - Tug hard on each. Nothing should move.

36. **Lock the tail to the rump**
   - Set the tail's hub on the rump, with the tail straight back. Turn both over.
   - Put in the two halves of the tail collar from below, one on each side. Drive two M3 × 10 mm screws through each, up into the tail.
   - The tail should swing freely. Pull it hard, up and back.

37. **Hang the tail servo in the rump**
   - Turn the rump over. Fit the servo from below, shaft through the hole, and drive two M2 × 6 mm screws.

38. **Fix the tail arm and its cap**
   - Drop in the servo arm, press it on and add the small screw that came with the servo.
   - Cover it with the teal cap and two M2 × 5 mm countersunk screws.

39. **Screw the rump to the body**
   - Lead the tail servo's cable forward, clear of the switch. Drive two M3 × 10 mm screws from above, one on each side of the tail.

40. **Put the servo board in the back**
   - Solder the board's pins and its power terminal first, if they came loose.
   - Stick copper foil in both halves of the thin spot inside the back, join them with a short wire, and solder the G5 lead to them.
   - Turn the back over and fix the board on its four posts, parts facing you, with M2 × 6 mm screws. The board mustn't touch the foil.

41. **Connect the servo board**
   - Lay the back beside the body. Red battery power goes to V+ and black to GND, in the screw terminal.
   - Then 3V3 to VCC, G to GND, G2 to SDA and G1 to SCL.
   - Plug in the 12 servos by their numbers, with the brown or black wire on the GND row. These 3-pin plugs are for signals only.
   - Tie the cables in two loose bundles, away from the hips and the neck.

42. **Test it before you close it**
   - Check with the meter that battery red and black aren't joined. Put four charged AA cells in the holder, plug it in and hold the unicorn in the air.
   - Switch on. Every joint should go to its middle and stay quiet. If anything buzzes, smokes or gets hot, switch off and find out why.
   - Run the software's joint test. Watch each cable through the whole motion. Then hold one lower leg still while the software tries to move it. Its fuse should cut in, and after five minutes that thigh should be no more than warm, under 55 °C. Let it cool and try the other legs.
   - Then switch off and unplug the battery.

43. **Screw the back on from inside**
   - Lower the back until its edges sit in the body, with no wire caught.
   - Reach up through the battery opening and drive four M3 × 12 mm screws.

44. **Put in the battery and close the door**
   - Plug in the battery holder. Push the joined plug up past the end of the battery into the space above it, wrapped in foam tape. No wire may lie under the holder or under the door. Fit the holder, then the door. Its narrow ends pass between the knees, with the legs straight.
   - Tighten its two screws. They stay in the door when you undo them. If one ever comes loose from the door, don't let children have the toy until it's back.
   - The door must stay screwed shut whenever children have the toy.

45. **Charge it the grown-up way**
   - Switch off, open the door and take out the cells. Charge them in their own charger, away from children.
   - Before you plug in USB, take the battery out.
   - Don't leave the unicorn in a hot car, since PLA goes soft.

46. **Check it before a child plays with it**
   - With the cells in, drop it four times from 0.9 m. It must pass: if anything cracks, opens or comes loose, don't give it to a child.
   - Hold one leg still for five minutes while it tries to walk. No outside surface may get hotter than 55 °C.
   - Pull the head, each leg and the tail as hard as you can, in every direction.
   - It isn't for sitting, standing or riding on. Tell the children, and anyone who looks after them.
   - Do the push, pull, drop and finger tests in docs/SAFETY.md of the kids-toys files.
   - Tug hard on both eyes, the ears, the horn, the tail, every cap and every rubber ring. Nothing may come off or loosen.
   - Feel for sharp edges, and for any gap that opens and closes on your fingertip.
   - Let it run for ten minutes. The body should be no more than warm.
   - Play with it together, on the floor, away from stairs. Do these checks again each week, and put the toy away if anything has cracked.
