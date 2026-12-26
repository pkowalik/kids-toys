# Bedtime bear

Breathes slowly, glows softly, hums and tells tiny stories, to help the day calm down.

![The bedtime bear](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Breathe with me” | Breathes in and out with you, three times, and its tummy shows how |
| “Tell me a story” | One of three very short ones |
| “Sing a song” | Hums a lullaby |
| Touch it, or “give me a hug” | Glows and leans in |
| “I had a bad dream” | Says to go and tell a grown-up, then breathes with you |
| “Good night bear” | Hums, lowers its head and falls asleep |

- Loud noises never set it off.
- It belongs on a shelf or table next to the bed, not in the bed: it is hard plastic with batteries and warm motors.
- Two motors, very quiet. Also a good first build.

The full list of words it knows is at the top of [`toy.h`](firmware/bedtime_bear/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| SG90 size micro servo, plastic gears, with one-arm and two-arm horns | 2 | plug 0 belly, in the body back; plug 1 head, in the neck |
| M5Stack Atom EchoS3R (C126-ECHO) | 1 | open box behind the sound holes in the door |
| Adafruit 815 PCA9685 servo board | 1 | back of the spine plate |
| Pololu S9V11F5 5 V regulator (item 2836) | 1 | in the body, between switch and servo board |
| WS2812B light on a 10 mm round board | 1 | behind the heart, on the tummy; data G7 |
| Panel slide switch, 19 mm screw spacing, 3 A | 1 | recessed in the floor |
| 4 x AA flat holder | 1 | inside of the battery door |
| AA NiMH cell | 4 | battery holder |
| Foil disc 18 mm | 2 | behind the paw pads: right G5 (pad 0), left G6 (pad 1) |
| 100k resistor | 2 | battery divider to G8 |
| Resettable fuse, 1.5 A hold | 1 | the battery holder's own red lead, within 20 mm of the holder |
| JST SM 2-pin plug and socket | 1 | battery only |
| 4-pin 2.54 mm jumper housing | 1 | signals to the servo board |
| resettable fuse 0.35 A hold | 2 | one in each motor's own red lead, checked on the bench |

**Screws and small hardware**

- 7 × M3x12 button head: 4 body halves, 2 head frame, 1 pusher
- 3 × M3x40 button head: head, from the back
- 4 × M3x16 button head with nylon patch: 3 neck, 1 head pivot
- 2 × M3x20 button head: battery door; captive, each keeps a locknut on it inside the door
- 4 × M3x8 button head + M3 wide washer 9 mm: servo ears
- 9 × M3 nut: body, neck, door pillars and head
- 3 × M3 nylon locknut: 1 head pivot, 2 captive door screws
- 19 × M2x6 self-tapping: boards, battery box, paw pads and small parts (not modelled)
- 2 × M2x8 countersunk + M2 nut: power switch (not modelled)

## Print

About **540 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [body back](hardware/stl/body_back.stl) | 1 | warm brown | 4 | 25% | 96 | print file has supports on; only small overhangs |
| [neck](hardware/stl/neck.stl) | 1 | dark brown | 6 | 60% | 36 | supports |
| [body front](hardware/stl/body_front.stl) | 1 | warm brown | 4 | 20% | 119 | print file has supports on; only small overhangs |
| [door](hardware/stl/door.stl) | 1 | warm brown | 4 | 25% | 36 | supports and a brim; prints on its narrow top edge |
| [tummy](hardware/stl/tummy.stl) | 1 | cream | 4 | 25% | 20 | print file has supports on; only small overhangs |
| [heart](hardware/stl/heart.stl) | 1 | peach | 3 | 100% | 4 | translucent PLA |
| [paw pad](hardware/stl/paw_pad.stl) | 2 | cream | 4 | 25% | 3 | grams are for each |
| [crank](hardware/stl/crank.stl) | 1 | teal | 4 | 100% | 1 |  |
| [pusher](hardware/stl/pusher.stl) | 1 | teal | 4 | 60% | 8 |  |
| [scarf](hardware/stl/scarf.stl) | 1 | teal | 4 | 20% | 23 | supports |
| [yoke](hardware/stl/yoke.stl) | 1 | dark brown | 5 | 60% | 15 |  |
| [bush](hardware/stl/bush.stl) | 1 | teal | 5 | 100% | 2 |  |
| [head back](hardware/stl/head_back.stl) | 1 | warm brown | 4 | 100% | 117 | solid on purpose, it balances the face; supports inside |
| [head front](hardware/stl/head_front.stl) | 1 | warm brown | 4 | 20% | 27 | supports inside |
| [muzzle](hardware/stl/muzzle.stl) | 1 | cream | 4 | 20% | 12 |  |
| [face](hardware/stl/face.stl) | 1 | dark brown | 4 | 40% | 15 | supports; prints on the backs of the two eye pads |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/bedtime_bear/bedtime_bear.ino` as [SETUP](../../docs/SETUP.md) shows.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | belly | 0 | 0° to 40° | 0° |
| 1 | head | 1 | -8° to 12° | 0° |

## Checked so far, on the computer

- The parts clear each other at the positions tried over the whole nod and breath.
- Estimated strength against a 70 N (16 lb) pull or push, where 2 is the target: head 3.8, sideways 7.8, eye pushed 3.3, eye pulled 4.6, tail and battery door pulled 10.8. A 133 N (30 lb) push on the battery door: 4.0.
- A separate look for hazards found a battery door that could be pushed in. The door is thicker now and rests on ledges.

## Not checked or not certain

- No drop test.
- Whether the head stays up when its motor rests depends on friction. Stops limit how far it can sink.
- Motor and arm sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
