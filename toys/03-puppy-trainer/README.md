# Puppy trainer

A puppy that knows no tricks at first. Children teach it the way real dogs are taught: when it does the right thing, pat its head.

![The puppy trainer](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Puppy school” | Shows one trick after another. Pat its head when you like one |
| Then “sit down”, “lie down”, “shake hands”, “take a bow”, “dance puppy”, “speak puppy” | Does the trick if it has learned it. If not, it tells you |
| “Good dog” | Counts as a pat. Wags its tail |
| “Go for a walk” | Shuffles along |
| “Forget your tricks” | Starts again from zero |

- It also forgets its tricks when it is switched off, so there is always something to teach.
- You teach it by patting, not by moving its legs: turning the legs by hand could break the little gears.

The full list of words it knows is at the top of [`toy.h`](firmware/puppy_trainer/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| MG90S size metal-gear micro servo, about 0.2 N.m | 4 | legs, plugs 0-3 |
| SG90 size micro servo | 3 | nod plug 4, tilt plug 5, tail plug 6 |
| M5Stack Atom EchoS3R (C126-ECHO) | 1 | lower body, USB down, reached with the battery out |
| Adafruit 815 PCA9685 servo board | 1 | two grooves in the lower body |
| 4xAA holder with 4 NiMH cells | 1 | on the battery door |
| Pololu S9V11F5 (item 2836) | 1 | floor, front left |
| LIS3DH motion board | 1 | floor, front right |
| WS2812 light | 1 | behind the paw tag |
| slide switch | 1 | belly, sunk |
| resettable fuse, 3 A hold | 1 | in the holder's red lead, within 2 cm, before the plug |
| resettable fuse, 0.35 A hold | 7 | red lead of each motor |

**Screws and small hardware**

- 4 × M3x30 button head, nylon patch: body halves, from below
- 2 × M3x20 button head, nylon patch: tail
- 2 × M3x20 button head: battery door, captive: M3 nylon push-on washer on each
- 8 × M3x16 button head, nylon patch: 4 collar, 4 head halves
- 2 × M3x12 button head, nylon patch: ears
- 2 × M3x10 button head, nylon patch: eyes
- 20 × M3 nut: one for each M3 screw
- 6 × M2x12 self-tapping: 4 tail bracket, 2 keeper
- 4 × M2x8 self-tapping: nod and tail motors
- 2 × M2x5 self-tapping: switch

## Print

About **570 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [body top](hardware/stl/body_top.stl) | 1 | golden brown | 3 | 20% | 149 | supports |
| [body low](hardware/stl/body_low.stl) | 1 | cream | 3 | 20% | 83 | supports |
| [door](hardware/stl/door.stl) | 1 | cream | 4 | 100% | 18 | solid, no supports |
| [leg fl part](hardware/stl/leg_fl_part.stl) | 2 | golden brown | 5 | 50% | 12 | left legs; no supports |
| [leg fr part](hardware/stl/leg_fr_part.stl) | 2 | golden brown | 5 | 50% | 12 | right legs; no supports |
| [neck](hardware/stl/neck.stl) | 1 | cream | 4 | 40% | 61 | no supports |
| [collar](hardware/stl/collar.stl) | 2 | red | 4 | 60% | 3 | no supports |
| [keeper](hardware/stl/keeper.stl) | 1 | cream | 4 | 60% | 2 | no supports |
| [tag](hardware/stl/tag.stl) | 1 | pale yellow, see-through | 3 | 30% | 4 | no supports |
| [tail hub](hardware/stl/tail_hub.stl) | 1 | cream | 4 | 60% | 4 | no supports |
| [tail part](hardware/stl/tail_part.stl) | 1 | golden brown | 5 | 60% | 19 | supports |
| [tail bracket](hardware/stl/tail_bracket.stl) | 1 | cream | 4 | 60% | 8 | no supports |
| [head top](hardware/stl/head_top.stl) | 1 | golden brown | 3 | 20% | 89 | supports |
| [head low](hardware/stl/head_low.stl) | 1 | cream | 3 | 20% | 65 | supports |
| [nose](hardware/stl/nose.stl) | 1 | dark blue | 4 | 100% | 2 | supports |
| [ear left](hardware/stl/ear_left.stl) | 2 | brown | 5 | 60% | 8 | supports |
| [eye white left](hardware/stl/eye_white_left.stl) | 2 | white | 3 | 40% | 1 | no supports |
| [eye dark left](hardware/stl/eye_dark_left.stl) | 2 | dark blue | 3 | 40% | 0 | no supports |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/puppy_trainer/puppy_trainer.ino` as [SETUP](../../docs/SETUP.md) shows.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | leg fl | 0 | -50° to 18° | 0° |
| 1 | leg fr | 1 | -75° to 18° | 0° |
| 2 | leg bl | 2 | -50° to 50° | 0° |
| 3 | leg br | 3 | -50° to 50° | 0° |
| 4 | head nod | 4 | -25° to 25° | 0° |
| 5 | head tilt | 5 | -20° to 20° | 0° |
| 6 | tail | 6 | -15° to 15° | 0° |

## Checked so far, on the computer

- In a physics simulation of the finished model it walks, sits, lies down, shakes hands, bows and dances without falling over, about 50 cm in six seconds on a hard floor.
- Estimated strength against a 70 N (16 lb) pull, where 2 is the target: ear 2.4, tail 2.7, leg 3.2, neck 3.9, nose 2.4, eye 10. A 133 N (30 lb) push on the battery door: 2.45, only if you print the door solid.
- A separate look for hazards found a nose on one tiny screw, a belly that came down on fingers and a tight gap at the tail. The nose is trapped inside the head now, its legs stop earlier, and the gap is wider.

## Not checked or not certain

- No drop test.
- The four leg motors must be strong metal-gear ones. With the weak plastic kind it walks badly and can't get up.
- Motor and arm sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
