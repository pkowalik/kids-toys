# Baby dragon

Chirps inside its egg, hatches when you lift the shell, purrs when it is petted and blows pretend fire made of light.

![The baby dragon](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Time to hatch”, then lift the shell off by hand | Peeks out, stretches its wings and says its first hello |
| “Breathe fire” | Glows orange and puffs, then giggles |
| “Fly dragon” | Flaps its wings |
| “Can you roar?” | A very small roar |
| Pet its head | Purrs like a kitten |
| “Are you hungry?” | Gobbles |
| “Dance dragon” | Dances |

- The easiest toy to build, with only three motors. Start here if it's your first.
- The shell is lifted by hand. No motor moves it.

The full list of words it knows is at the top of [`toy.h`](firmware/baby_dragon/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| SG90 micro servo | 3 | chest (turn, wings) and neck (nod); long arms cut to 13 mm |
| M5Stack Atom EchoS3R | 1 | rails at the front of the egg, behind the small holes |
| Adafruit 815 servo board | 1 | rails at the back |
| LIS3DH-type motion board 25.4 x 17.8, can feel a knock on the closed egg | 1 | rails at the dragon's left |
| WS2812 light on a 10 mm board | 1 | behind the belly |
| 4xAA holder and NiMH cells | 1 | on the bottom door |
| 5 V regulator | 1 | bottom door, front |
| slide switch | 1 | recess under the bottom door |
| copper foil pads | 2 | G5 under the crown, G6 behind the belly with a hole for the light |
| resettable fuse 0.35 A hold | 3 | one in each motor's own red lead, checked on the bench |

**Screws and small hardware**

- 4 M3x12 button + nut: dragon to egg
- 2 M3x12 button + nut + O-ring 2.5x1.5 (captive): bottom door
- 4 M3x10 locking + nut: collar
- 4 M3x12 locking + nut: head halves
- 2 M3x16 locking (nylon patch) + nut: wings
- 3 M2x8: keeper
- 2 M2x6: turning motor
- 2 M2x8: nodding motor
- 4 M2x8: eyes, from inside
- 2 M2x5: switch

## Print

About **550 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [cup](hardware/stl/cup.stl) | 1 | lavender | 3 | 20% | 129 | supports under small ledges |
| [shell](hardware/stl/shell.stl) | 1 | lavender | 3 | 20% | 143 | zigzag down, 8 mm brim |
| [door](hardware/stl/door.stl) | 1 | lavender | 5 | 100% | 33 |  |
| [body](hardware/stl/body.stl) | 1 | green | 3 | 20% | 82 | small supports |
| [belly](hardware/stl/belly.stl) | 1 | natural or cream, translucent | 3 | 30% | 5 |  |
| [keeper](hardware/stl/keeper.stl) | 1 | green | 3 | 40% | 5 |  |
| [neck](hardware/stl/neck.stl) | 1 | green | 4 | 40% | 46 | small supports |
| [collar half](hardware/stl/collar_half.stl) | 2 | yellow | 4 | 40% | 6 |  |
| [gear left](hardware/stl/gear_left.stl) | 1 | yellow | 4 | 60% | 5 |  |
| [gear right](hardware/stl/gear_right.stl) | 1 | yellow | 4 | 60% | 5 | teeth on the other side |
| [wing left](hardware/stl/wing_left.stl) | 1 | yellow | 4 | 100% | 10 |  |
| [wing right](hardware/stl/wing_right.stl) | 1 | yellow | 4 | 100% | 10 | mirrored |
| [face](hardware/stl/face.stl) | 1 | green | 3 | 20% | 27 | split face down, supports inside |
| [head back](hardware/stl/head_back.stl) | 1 | green | 3 | 20% | 26 | split face down, supports |
| [horn left](hardware/stl/horn_left.stl) | 2 | yellow | 4 | 60% | 2 |  |
| [eye white left](hardware/stl/eye_white_left.stl) | 2 | white, then dark blue | 4 | 100% | 3 | one print with eye_dark: change color at 6.4 mm height |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/baby_dragon/baby_dragon.ino` as [SETUP](../../docs/SETUP.md) shows.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | head nod | 0 | -20° to 25° | 0° |
| 1 | head turn | 1 | -30° to 30° | 0° |
| 2 | wings | 2 | 0° to 35° | 0° |

## Checked so far, on the computer

- The egg opens, and the head and wings clear the shell and each other at the positions tried.
- Estimated strength against a 70 N (16 lb) pull or push, where 2 is the target: head 3.4, wing 2.05 (almost nothing to spare), eye pushed 7.7. A 133 N (30 lb) push on the battery door: 2.4.
- A separate look for hazards found eyes that could be poked in, wing screws that could work loose and a pinch behind the head. The eyes now sit on solid plastic, the screws are a locking kind, and the head turns less.

## Not checked or not certain

- No drop test, no hard poke at the belly.
- Twisting a wing hard can strip the small gears.
- Motor and arm sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
