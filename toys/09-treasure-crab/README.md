# Treasure crab

Hide its little treasure chest, then carry the crab around: it feels when it gets closer and calls “warmer!” or “colder!”.

![The treasure crab](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Find the treasure” | Starts the hunt. Its eyes rise as you get closer |
| “Go left”, “go right” | Scuttles sideways, as crabs do |
| “Snap your claws” | Click click |
| “Time to hide”, or touch its back | Hides behind its claws |
| “Dance crab” | Dances |

- The chest has its own tiny radio board and batteries. It only whispers its name over Bluetooth, and the crab only listens during a hunt.
- Radio is a rough guide: walls, furniture and people soak it up. “Hot” means about an arm's length.
- The wheels stop when it is picked up, and without the motion board they never start.

The full list of words it knows is at the top of [`toy.h`](firmware/treasure_crab/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| SG90-size micro servo | 3 | left claw (plug 0), right claw (1), eyes (2). Long arms cut to 10.5 mm |
| FS90R continuous rotation servo | 2 | front wheel (plug 3), back wheel (4) |
| LIS3DH motion board, Adafruit 2809 | 1 | bottom plate, back left; on the servo board's I2C wires, 3.3 V |
| M5Stack Atom EchoS3R | 1 | dock at the front right, USB down |
| Adafruit 815 servo board | 1 | rails at the back |
| 5 V regulator Pololu S9V11F5, item 2836 | 1 | bottom plate, back left |
| 4xAA holder and NiMH cells | 1 | battery door |
| slide switch rated 3 A or more | 2 | recess in the bottom plate, and in the chest's bottom |
| WS2812 light on a 10 mm board | 1 | under the back button, G7 |
| resettable fuse 3 A hold | 1 | the crab's battery holder's own red lead, within 20 mm of the holder |
| resettable fuse 0.35 A hold | 5 | one in each motor's own red lead, checked on the bench |
| Schottky diode 1N5817 | 1 | regulator to brain |
| 100 kOhm resistor | 2 | battery reading on G8 |
| copper foil ring 25/16 mm | 1 | inside the back button: G6 |
| Seeed Studio XIAO ESP32C3 | 1 | treasure chest, back wall |
| 3xAAA holder and cells | 1 | treasure chest, on its bottom |
| resettable fuse 0.5 A hold | 1 | the chest's battery holder's own red lead, within 20 mm of the holder |

**Screws and small hardware**

- 2 M3x12 button + nut + nylon holding washer (captive): battery door
- 2 M3x12 button + nut + nylon holding washer (captive): chest bottom
- 6 M3x12 with nylon locking patch + nut: bottom plate
- 2 M3x12 with nylon locking patch + nut: claws
- 8 M3x12 with nylon locking patch + nut: face, hidden under the claws
- 4 M3x16 with nylon locking patch + nut: eye halves
- 4 M3x10 with nylon locking patch + nut: eye caps
- 3 M3x10 with nylon locking patch + nut: back button, from inside
- 8 M2x8: claw motors and wheel motor straps
- 4 M2x5: both switches

## Print

About **570 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [shell](hardware/stl/shell.stl) | 1 | coral red | 3 | 15% | 158 | open side down, supports inside, brim |
| [face](hardware/stl/face.stl) | 1 | cream | 5 | 100% | 51 | solid, 5 walls, back side down |
| [eyes front](hardware/stl/eyes_front.stl) | 1 | coral red | 4 | 40% | 40 | flat side down, supports |
| [eyes back](hardware/stl/eyes_back.stl) | 1 | coral red | 4 | 40% | 45 | back of the drum down, supports |
| [eye white left](hardware/stl/eye_white_left.stl) | 2 | white | 4 | 100% | 5 | two colors in one print: change from white to dark blue at 8.2 mm |
| [eye cap left](hardware/stl/eye_cap_left.stl) | 2 | teal | 5 | 80% | 6 | both are the same; supports |
| [button](hardware/stl/button.stl) | 1 | white | 4 | 60% | 5 | translucent; top down; pause at 1.6 mm for copper foil |
| [hub left](hardware/stl/hub_left.stl) | 2 | yellow | 4 | 100% | 6 | solid |
| [claw left](hardware/stl/claw_left.stl) | 2 | coral red | 4 | 40% | 20 | both are the same; front down, supports |
| [wheel left](hardware/stl/wheel_left.stl) | 2 | dark blue | 4 | 100% | 6 | both are the same; solid, no supports |
| [chassis](hardware/stl/chassis.stl) | 1 | teal | 4 | 60% | 59 | underside down, supports under the plate |
| [strap left](hardware/stl/strap_left.stl) | 2 | teal | 4 | 100% | 1 | no supports |
| [door](hardware/stl/door.stl) | 1 | teal | 5 | 80% | 26 | no supports |
| [chest box](hardware/stl/chest_box.stl) | 1 | brown | 4 | 20% | 78 | open side down |
| [chest door](hardware/stl/chest_door.stl) | 1 | dark brown | 4 | 80% | 23 | no supports |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/treasure_crab/treasure_crab.ino` as [SETUP](../../docs/SETUP.md) shows.

The chest has its own program: open `firmware/treasure_chest/treasure_chest.ino`, choose the board **XIAO_ESP32C3**, and put it on over its own USB plug before you close the chest. Its three AAA cells go through a 0.5 A fuse and the little switch to the board's battery pads. Switch the chest off after the hunt.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | claw l | 0 | 0° to 60° | 0° |
| 1 | claw r | 1 | 0° to 60° | 0° |
| 2 | eyes | 2 | -30° to 30° | 0° |
| 3 | wheel f | 3 | -90° to 90° | 0° |
| 4 | wheel b | 4 | -90° to 90° | 0° |

## Checked so far, on the computer

- No collisions when each joint moves alone over its whole range.
- Estimated strength against a 70 N (16 lb) pull, where 2 is the target: claw 3.3, eye stalk 3.7, eye 12, face at the claw 9.5, back button 14. A 133 N (30 lb) push: battery door 3.6, bottom plate 2.2, bottom of the chest 4.1.
- A separate look for hazards found rubber rings that could come off the wheels, nuts that could drop into the wiring, and wheels that could start in somebody's hands. The rings are gone, the nuts are locked in, and the program stops every motor except the eyes when the crab is lifted.

## Not checked or not certain

- No drop test.
- How well the radio tells warmer from colder in your home. Try it, and tell children it's a nose, not a map.
- Plain PLA wheels may slip on a very smooth floor. Printing them in TPU would grip better.
- Motor, board and battery holder sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
