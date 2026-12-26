# Simon Says robot

Calls out moves and watches with its little camera: do them if Simon says so, freeze if he doesn't.

![The simon says robot](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Let's play”, or touch its chest | Explains the rules and starts eight rounds |
| “Simon says, wave your arms!” | Move, and it cheers |
| “Jump up and down!”, without Simon | Freeze! It sees whoever moves. The robot does the move itself, to trick you |
| “Stop the game” | Stops |
| “Dance robot”, “wave to me” | Does just that |

- The camera board only counts how much of the picture is moving. It can tell moving from standing still, but not a jump from a wave, and it doesn't know who anybody is.
- Pictures never leave the camera board and are never kept. Wi-Fi and Bluetooth are never switched on.
- It needs a lit room, and players about two big steps away.

The full list of words it knows is at the top of [`toy.h`](firmware/simon_robot/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| SG90-size micro servo | 4 | all in the body: left arm (plug 0), right arm (1), head (2), waist (3). Long arms cut to 10.5 mm |
| M5Stack Atom EchoS3R | 1 | dock at the front of the base, USB down |
| M5Stack AtomS3R-CAM, SKU C126-CAM | 1 | head, looks out through the nose, ports up |
| Adafruit 815 servo board | 1 | rails at the back of the base |
| 5 V regulator Pololu S9V11F5, item 2836 | 1 | door |
| 4xAA holder and NiMH cells | 1 | door |
| slide switch rated 3 A or more | 1 | recess in the door |
| WS2812 light on a 10 mm board | 1 | behind the chest cover, G7 |
| resettable fuse 1.5 A hold | 1 | the battery holder's own red lead, within 20 mm of the holder |
| resettable fuse 0.35 A hold | 4 | one in each motor's own red lead, checked on the bench |
| Schottky diode 1N5817 | 1 | regulator to brain |
| 100 kOhm resistor | 2 | battery reading on G8 |
| copper foil ring 25/16 mm | 1 | inside the chest cover: G5 |

**Screws and small hardware**

- 2 M3x12 button + nut + nylon holding washer (captive): door
- 4 M3x14 with nylon locking patch + nut: waist plate to base
- 6 M3x14 with nylon locking patch + nut: body halves
- 4 M3x16 with nylon locking patch + nut: head halves
- 2 M3x12 with nylon locking patch + nut: arms
- 3 M3x10 with nylon locking patch + nut: chest light, from inside
- 4 M2x8: arm motors
- 2 M2x5: switch

## Print

About **490 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [base](hardware/stl/base.stl) | 1 | dark blue | 3 | 15% | 98 | top down, no supports |
| [door](hardware/stl/door.stl) | 1 | dark blue | 4 | 60% | 45 | no supports |
| [waist](hardware/stl/waist.stl) | 1 | yellow | 4 | 60% | 17 | no supports |
| [body front](hardware/stl/body_front.stl) | 1 | sky blue | 5 | 100% | 76 | solid, 5 walls, split face down, supports |
| [body back](hardware/stl/body_back.stl) | 1 | sky blue | 3 | 20% | 89 | split face down |
| [chest](hardware/stl/chest.stl) | 1 | white | 4 | 60% | 5 | translucent; front down; pause at 1.6 mm for copper foil |
| [neck](hardware/stl/neck.stl) | 1 | yellow | 4 | 60% | 21 | top down |
| [head front](hardware/stl/head_front.stl) | 1 | cream | 4 | 50% | 40 | split face down, supports |
| [head back](hardware/stl/head_back.stl) | 1 | cream | 3 | 30% | 41 | back down, supports |
| [button](hardware/stl/button.stl) | 1 | coral | 4 | 100% | 4 | solid, supports under the stem step |
| [eye white left](hardware/stl/eye_white_left.stl) | 2 | white | 4 | 100% | 5 | two colors in one print: change from white to dark blue at 8.2 mm |
| [hub left](hardware/stl/hub_left.stl) | 2 | yellow | 4 | 100% | 6 | solid |
| [arm left](hardware/stl/arm_left.stl) | 2 | yellow | 4 | 40% | 16 | both arms are the same; front down, supports |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/simon_robot/simon_robot.ino` as [SETUP](../../docs/SETUP.md) shows.

The camera board gets its own program: open `firmware/simon_camera/simon_camera.ino`, keep the same board settings as for the brain, and put it on over its own USB plug before you close the head. It hangs on the same four wires as the servo board: 5 V, ground, G2 to its G2 and G1 to its G1. Without the camera the robot still calls out the moves, it just can't tell who moved.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | arm l | 0 | 0° to 170° | 0° |
| 1 | arm r | 1 | 0° to 170° | 0° |
| 2 | head turn | 2 | -50° to 50° | 0° |
| 3 | waist | 3 | -35° to 35° | 0° |

## Checked so far, on the computer

- The parts clear each other over the full range of every joint, moving one at a time.
- Estimated strength, where 2 is the target: shoulder with a 70 N (16 lb) pull at the hand 2.3, arm bent 2.3, head pulled 4.6, body pulled off its base 3.5, eye pulled 8.6, eye pushed 4.2, chest light 12. A 133 N (30 lb) push on the battery door: 4.0.
- A separate look for hazards found a shoulder that could crack, and eyes and buttons held only by tiny screws. The body is solid there now, and the eyes and button have rims trapped inside the head.

## Not checked or not certain

- No drop test.
- It sees movement, not poses: it knows whether somebody moved, not whether you touched your nose or your toes.
- The camera, motor and brain sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
