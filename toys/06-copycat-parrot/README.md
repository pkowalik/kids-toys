# Copycat parrot

Repeats what children say in a silly voice, dances on its perch and tells terrible jokes.

![The copycat parrot](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Copy me”, or touch its tummy | Says “Your turn!”, glows green, listens for 3 seconds and squawks it back. Three turns |
| “Tell me a joke” | Groan |
| “Dance parrot” | Sways and flaps |
| “Pretty bird”, or pet its head | Puffs up proudly |
| “Want a cracker?” | Yum |
| “Be quiet parrot” | Calms down for a while |

- What it hears is kept for a moment in its memory, played back once and wiped. It is never saved or sent.

The full list of words it knows is at the top of [`toy.h`](firmware/copycat_parrot/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| SG90 micro servo | 4 | body (sway, wings) and head (nod, beak); arms cut at 11 mm, the beak's at 6.9 mm |
| M5Stack Atom EchoS3R | 1 | slot at the right-hand wall of the base (+X), behind the small holes |
| Adafruit 815 servo board | 1 | left wall of the base (-X), plugs facing in |
| WS2812 light on a 10 mm board | 1 | behind the window at the front of the base |
| 4xAA holder and NiMH cells | 1 | on the bottom door |
| Pololu S9V11F5 regulator (2836) | 1 | bottom door |
| slide switch | 1 | recess in the bottom door |
| PTC fuse, 1.5 A hold | 1 | battery red lead |
| PTC fuse, 0.35 A hold | 4 | one in the red wire of each motor |
| copper foil pads 25 x 25 mm | 2 | G5 inside the top front of the head, G6 inside the belly |

**Screws and small hardware**

- 8 M3x20 button, nylon patch + nut: body halves (4), head halves (4)
- 4 M3x12 button, nylon patch + nut: post to base
- 2 M3x16 button, nylon patch + nut: wings
- 4 M3x12 button, cuts its own thread: sway motor plate
- 3 M3x12 button + nut + O-ring 2.5x1.5 (captive): battery door
- 4 M2x10: eyes, from behind
- 4 M2x8: feet
- 2 M3x10 button, nylon patch + nut: crest
- 2 M2x5: sway motor
- 4 M2x6: servo board
- 2 M2x6: light window
- 2 M2x4: switch

## Print

About **530 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [base](hardware/stl/base.stl) | 1 | #c9976a | 3 | 25% | 114 | upside down on its flat top, no supports expected |
| [door](hardware/stl/door.stl) | 1 | #c9976a | 5 | 60% | 46 |  |
| [window](hardware/stl/window.stl) | 1 | #f4fff4 | 2 | 15% | 3 | natural or clear, must let light through |
| [post](hardware/stl/post.stl) | 1 | #c9976a | 5 | 70% | 32 |  |
| [body back](hardware/stl/body_back.stl) | 1 | red | 3 | 25% | 83 | flat side down, supports inside only |
| [body front](hardware/stl/body_front.stl) | 1 | yellow | 3 | 25% | 62 | flat side down, supports inside only |
| [motor plate](hardware/stl/motor_plate.stl) | 1 | red | 4 | 50% | 8 |  |
| [yoke](hardware/stl/yoke.stl) | 1 | yellow | 4 | 50% | 11 |  |
| [neck](hardware/stl/neck.stl) | 1 | red | 4 | 60% | 21 | on its side, supports |
| [head back](hardware/stl/head_back.stl) | 1 | red | 3 | 25% | 52 | flat side down, supports inside only |
| [face](hardware/stl/face.stl) | 1 | red | 3 | 25% | 55 | flat side down, supports inside only. The upper beak is part of it: change from red to yellow at 41.9 mm (its STL holds both, overlapping, so the slicer joins them) |
| [beak low](hardware/stl/beak_low.stl) | 1 | yellow | 6 | 100% | 4 | lying on its top edge, supports; never standing on its side |
| [crest](hardware/stl/crest.stl) | 1 | #2f7de0 | 4 | 50% | 5 |  |
| [wing left](hardware/stl/wing_left.stl) | 1 | #2f7de0 | 6 | 100% | 15 | solid: outside face down, no supports |
| [wing right](hardware/stl/wing_right.stl) | 1 | #2f7de0 | 6 | 100% | 15 | mirrored, solid |
| [foot left](hardware/stl/foot_left.stl) | 2 | yellow | 4 | 60% | 2 |  |
| [eye white left](hardware/stl/eye_white_left.stl) | 1 | #ffffff | 3 | 40% | 2 | one print with eye_dark_left: white, then dark blue |
| [eye white right](hardware/stl/eye_white_right.stl) | 1 | #ffffff | 3 | 40% | 2 | one print with eye_dark_right |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/copycat_parrot/copycat_parrot.ino` as [SETUP](../../docs/SETUP.md) shows.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | head nod | 0 | -20° to 5° | 0° |
| 1 | beak | 1 | 0° to 8° | 0° |
| 2 | wings | 2 | 0° to 45° | 0° |
| 3 | sway | 3 | -15° to 15° | 0° |

## Checked so far, on the computer

- No collisions in 54 positions with all joints moving together.
- Estimated strength against a 70 N (16 lb) pull or push, where 2 is the target: lower beak 2.4, upper beak 5.2, crest 3.4, wing 2.2, tail 2.7, neck 3.0, post 2.35, eye pushed 3.3. A 133 N (30 lb) push on the battery door: 2.2.
- A separate look for hazards found a thin beak that could snap or nip, and a crest held by tiny screws. The beak is thicker now, carried on both sides and opens only a little, and the crest sits on locking screws.

## Not checked or not certain

- No drop test, and no pull on an eye.
- At a full nod the gap under the beak gets down to roughly 8 mm. The motor is weak, but show children to keep fingers out.
- Motor, light and speaker sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
