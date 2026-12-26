# Story owl

Tells little adventures, and lets the child choose what happens next, by speaking or by touching a wing.

![The story owl](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Tell me a story” | Begins, then asks: the forest or the sea? |
| “The forest”, “hide”, “help him”, “sing” … | The story goes the way you chose |
| Touch the left or the right wing | Picks the first or the second answer. Good for quiet children |
| “Tell me about owls” | A small true fact |
| “Good night owl” | Closes its eyes |

- There are 2 beginnings and 8 ways through the stories. Write your own in `voice.txt` and the `STORY` table in `toy.h`.
- It can't hear while it is talking, so wait until it has finished asking.

The full list of words it knows is at the top of [`toy.h`](firmware/story_owl/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| SG90-size micro servo | 3 | body: head turn (plug 0) and wings (plug 2); head: eyelids (plug 1). Long arms cut to 13.3 mm |
| M5Stack Atom EchoS3R | 1 | dock at the front of the stump, USB down |
| Adafruit 815 servo board | 1 | rails at the back of the stump |
| 5 V regulator Pololu S9V11F5, item 2836, 7.6 x 11.4 mm | 1 | door |
| 4xAA holder and NiMH cells | 1 | door |
| slide switch | 1 | recess in the door |
| WS2812 light on a 10 mm board | 1 | behind the moon, G7 |
| resettable fuse 1.5 A hold | 1 | the battery holder's own red lead, within 20 mm of the holder |
| Schottky diode 1N5817 | 1 | regulator to brain |
| 100 kOhm resistor | 2 | battery reading on G8 |
| copper foil pad | 2 | inside the wings: G5 left, G6 right |
| resettable fuse 0.35 A hold | 3 | one in each motor's own red lead, checked on the bench |

**Screws and small hardware**

- 4 M3x14 button + nut: owl to stump
- 2 M3x10 button + nut + nylon holding washer (captive): door
- 2 M3x14 with nylon locking patch + nut: body halves
- 4 M3x16 with nylon locking patch + nut: head halves
- 2 M3x18 (not 20) with nylon locking patch + nut: wings
- 2 M3x35: eyelid axles, through the eyes
- 4 M2x8: eyes
- 3 M2x5: face
- 2 M2x5: moon
- 2 M2x8: wing motor
- 2 M2x6: eyelid motor
- 2 M2x5: switch
- 1 M2x5: eyelid gear
- 2 small screws that come with the motor arms (turn, lids)

## Print

About **480 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [stump](hardware/stl/stump.stl) | 1 | brown | 3 | 15% | 95 | top down, no supports |
| [door](hardware/stl/door.stl) | 1 | brown | 3 | 40% | 28 | no supports |
| [feet](hardware/stl/feet.stl) | 1 | orange | 3 | 40% | 9 | no supports |
| [body front](hardware/stl/body_front.stl) | 1 | blue | 3 | 15% | 54 | split face down, supports |
| [body back](hardware/stl/body_back.stl) | 1 | blue | 3 | 20% | 83 | split face down |
| [moon](hardware/stl/moon.stl) | 1 | white | 3 | 30% | 5 | translucent PLA |
| [neck](hardware/stl/neck.stl) | 1 | blue | 4 | 40% | 31 | foot down |
| [lids](hardware/stl/lids.stl) | 1 | lilac | 4 | 50% | 9 | supports |
| [lid gear](hardware/stl/lid_gear.stl) | 1 | orange | 4 | 60% | 3 |  |
| [eye ball left](hardware/stl/eye_ball_left.stl) | 1 | yellow, then dark blue | 3 | 40% | 17 | two colors in one print: change from yellow to dark blue at 21.7 mm |
| [eye ball right](hardware/stl/eye_ball_right.stl) | 1 | yellow, then dark blue | 3 | 40% | 17 | two colors in one print: change from yellow to dark blue at 21.7 mm |
| [head front](hardware/stl/head_front.stl) | 1 | blue | 3 | 15% | 29 | split face down, supports |
| [head back](hardware/stl/head_back.stl) | 1 | blue | 3 | 15% | 42 | split face down |
| [face](hardware/stl/face.stl) | 1 | cream | 4 | 40% | 8 | supports |
| [beak](hardware/stl/beak.stl) | 1 | orange | 4 | 60% | 2 |  |
| [wing gear left](hardware/stl/wing_gear_left.stl) | 1 | orange | 4 | 60% | 6 |  |
| [wing gear right](hardware/stl/wing_gear_right.stl) | 1 | orange | 4 | 60% | 6 | the right one has its teeth shifted by 9 deg |
| [wing left](hardware/stl/wing_left.stl) | 1 | green | 4 | 100% | 19 | dots down; pause at 4 mm for copper foil |
| [wing right](hardware/stl/wing_right.stl) | 1 | coral | 4 | 100% | 19 | dots down; pause at 4 mm for copper foil |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/story_owl/story_owl.ino` as [SETUP](../../docs/SETUP.md) shows.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | head turn | 0 | -80° to 80° | 0° |
| 1 | eyelids | 1 | 0° to 80° | 0° |
| 2 | wings | 2 | 0° to 40° | 0° |

## Checked so far, on the computer

- The parts clear each other at the positions tried, moving one joint at a time.
- Estimated strength against a 70 N (16 lb) pull or push, where 2 is the target: wing 2.1, eye pushed 2.9, eye pulled 2.5, head 2.7.
- A separate look for hazards found wing screws that were too short to lock. They are longer now.

## Not checked or not certain

- No drop test, and no sideways twist on a wing.
- The touch foil sits behind 1.4 mm of plastic. You may need to change the touch threshold.
- A closing eyelid can nip a fingertip. Its motor is weak, but show children to leave the eyes alone.
- Motor and arm sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
