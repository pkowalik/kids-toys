# Stompy dinosaur

A chubby plant eater that waddles, stomps, and answers a roar with a roar.

![The stompy dinosaur](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Walk dinosaur”, “go back”, “turn around” | Waddles off, one big foot at a time |
| Roar at it | Roars back, or hides. It is a little bit shy |
| “Stomp your feet” | Boom, boom, boom |
| “Are you hungry?” | Only eats leaves |
| Pat the crest on its head | It tickles! |
| “Dance dinosaur” | Dances |

- It leans onto one foot to lift the other, like a penguin.
- Hard, flat floors only.

The full list of words it knows is at the top of [`toy.h`](firmware/stompy_dinosaur/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| Metal-gear micro servo, MG90 size, about 0.2 N·m | 4 | hips (plugs 0, 1) and ankles (2, 3); long arms cut to 10.5 mm |
| SG90-size micro servo | 2 | jaw (4) and tail (5); long arms cut to 10.5 mm |
| M5Stack Atom EchoS3R | 1 | neck, behind the small holes, USB down |
| Adafruit 815 servo board | 1 | two posts in the back half |
| Motion board 25.4 x 17.8 (LIS3DH type) | 1 | on the tail keeper |
| 5 V regulator Pololu S9V11F5, item 2836 | 1 | on the tail keeper |
| 4xAA holder and NiMH cells | 1 | front half, behind the belly door |
| slide switch rated 3 A or more | 1 | inside, on the floor of the body, knob through a slot |
| WS2812 light on a 10 mm board | 1 | under the crest, G7 |
| resettable fuse 3 A hold | 1 | the battery holder's own red lead, within 20 mm of the holder |
| resettable fuse about 0.35 A hold | 6 | red lead of each motor |
| Schottky diode 1N5817 | 1 | regulator to brain |
| 100 kOhm resistor | 2 | battery reading on G8 |
| copper foil 16 x 8 mm | 1 | inside the crest: pat pad G5 |
| soft foam | 1 | 3 mm pads in front of the hip motors |

**Screws and small hardware**

- 8 M3x14 with nylon locking patch + nut: body halves
- 4 M3x16 with nylon locking patch + nut: ankle caps, from below
- 4 M3x12 with nylon locking patch + nut: tail keeper
- 2 M3x10 with nylon locking patch + nut: jaw
- 2 M3x10 with nylon locking patch + nut: eyes, from inside
- 2 M3x12 + nut + nylon holding washer (captive): belly door
- 4 M2x6: servo board
- 2 M2x5: switch, from inside

## Print

About **580 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [body front](hardware/stl/body_front.stl) | 1 | teal | 3 | 15% | 113 | split face down, supports also inside, brim |
| [body back](hardware/stl/body_back.stl) | 1 | teal | 4 | 25% | 185 | split face down, supports also inside, brim |
| [leg left](hardware/stl/leg_left.stl) | 2 | dark teal | 4 | 30% | 32 | both legs are the same; upside down, supports |
| [foot left](hardware/stl/foot_left.stl) | 1 | dark teal | 4 | 40% | 28 | sole down |
| [foot right](hardware/stl/foot_right.stl) | 1 | dark teal | 4 | 40% | 28 | sole down |
| [cap left](hardware/stl/cap_left.stl) | 2 | yellow | 4 | 60% | 9 | both caps are the same; supports |
| [door](hardware/stl/door.stl) | 1 | cream | 5 | 100% | 68 | back down, supports and a brim |
| [jaw](hardware/stl/jaw.stl) | 1 | cream | 4 | 60% | 34 | supports |
| [jaw hub](hardware/stl/jaw_hub.stl) | 2 | yellow | 4 | 100% | 4 | solid |
| [tail](hardware/stl/tail.stl) | 1 | dark teal | 4 | 20% | 16 | upside down, supports |
| [keeper](hardware/stl/keeper.stl) | 1 | dark teal | 4 | 60% | 7 |  |
| [crest](hardware/stl/crest.stl) | 1 | yellow | 4 | 100% | 5 | translucent; supports; solid |
| [eye white left](hardware/stl/eye_white_left.stl) | 2 | white | 4 | 100% | 3 | two colors in one print: change from white to dark blue at 8.6 mm |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/stompy_dinosaur/stompy_dinosaur.ino` as [SETUP](../../docs/SETUP.md) shows.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | hip l | 0 | -20° to 20° | 0° |
| 1 | hip r | 1 | -20° to 20° | 0° |
| 2 | foot l | 2 | -25° to 25° | 0° |
| 3 | foot r | 3 | -25° to 25° | 0° |
| 4 | jaw | 4 | 0° to 14° | 0° |
| 5 | tail | 5 | -20° to 20° | 0° |

## Checked so far, on the computer

- In a physics simulation of the finished model it waddles forward and back, turns, stomps and dances without falling over: about 20 cm in seven seconds on a hard floor.
- Estimated strength against a 70 N (16 lb) pull, where 2 is the target: leg 2.55, arm 2.6, head 3.9, switch 3.7. A 133 N (30 lb) push on the battery door: 12.9, printed solid.
- A separate look for hazards found a switch that could come off, a jaw and tail that closed on fingers, and a pick-up sensor that didn't work. The switch goes in from inside now, the gaps stay wide, and every motor stops when it is lifted.

## Not checked or not certain

- No drop test.
- The leg motors must be strong metal-gear ones. With weak ones it only gets half as far.
- It needs a hard, flat floor.
- Motor and arm sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
