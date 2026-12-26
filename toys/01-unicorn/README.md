# Unicorn

Looks like a unicorn, behaves like a horse. It walks and trots on its own four legs, and never says a word: it nickers, snorts and munches.

![The unicorn](docs/toy.jpg)

![Film](docs/film.gif)

*Its real program, played on the 3D model. [Watch it with sound](docs/film.mp4).*

> Nobody has built this one yet. It is meant for ages 4 and up with an adult nearby. Read [Safety](../../docs/SAFETY.md) first.

## What it does

| You | It |
|---|---|
| “Hello unicorn” | Pricks up its ears, neighs and nods |
| “Walk on”, “trot unicorn” | Sets off. “Whoa” stops it |
| “Are you hungry?” | Nods and paws the ground |
| “Have a carrot” | Sniffs and munches |
| Stroke its neck | Leans in, swishes its tail, glows softly |
| Pat its back | Swishes its tail |
| “Take a bow”, “dance unicorn” | Does just that |
| A sudden loud noise | Startles, looks around, calms down |
| Nothing for a while | Grazes, flicks its ears, rests a leg, then dozes off |

- It walks by moving diagonal legs together, like a real trot.
- Play on a hard, flat floor. Thick carpet will trip it.

The full list of words it knows is at the top of [`toy.h`](firmware/unicorn/toy.h).

## Buy

Everything in [the shared parts list](../../docs/PARTS.md#for-every-toy), and:

| What | How many | Where it goes |
|---|---|---|
| 0.35 A resettable fuse (PTC) | 12 | red lead of every motor |
| 3 A resettable fuse (PTC) | 1 | red lead of the battery holder, within 2 cm of it, before the plug |
| metal-gear micro servo, MG90 size (Adafruit 1143) | 9 | 8 in the thighs, 1 nod servo in the neck |
| plastic micro servo, SG90 size | 3 | head turn, ears, tail |
| brain, Atom EchoS3R/VoiceS3R | 1 | chest, USB toward the battery |
| Adafruit 815 servo board | 1 | under the back |
| 4xAA holder with NiMH cells | 1 | belly, behind the door |
| Pololu S9V11F5 (item 2836) 5 V step-up/down regulator | 1 | rear floor |
| LIS3DH motion board | 1 | rear floor |
| slide switch rated 3 A or more | 1 | recessed in the rear belly |
| WS2812 10 mm light | 1 | under the horn |
| O-ring 30 x 4 | 4 | hooves |
| compression spring 12 OD x 0.7 x 16 | 1 | under the horn |

**Screws and small hardware**

- 2 M3 nylon lock nut (battery door)
- 20 M2x5 countersunk
- 4 M2x10 countersunk
- 2 M2x4 pan head, self-tapping
- 8 M2x6 pan head, self-tapping
- 22 M2x8 pan head, self-tapping
- 4 M2x10 pan head, self-tapping
- 6 M3x10 button head, nylon patch
- 9 M3x12 button head, nylon patch
- 22 M3x14 button head, nylon patch
- 4 M3x16 button head, nylon patch
- 8 M3x20 button head, nylon patch
- 2 M3x5 countersunk
- 2 M3x8 countersunk
- 3 M3 nut
- 6 M3 thin nut, 1.8 mm (head collar)

## Print

About **710 g of filament**, supports not counted. Tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. 0.4 mm nozzle. The [3MF files](hardware/3mf) hold the whole toy, already laid out with these settings; the [STL files](hardware/stl) are single parts.

| Part | Copies | Color | Walls | Infill | Grams | Tip |
|---|---|---|---|---|---|---|
| [body](hardware/stl/body.stl) | 1 | cream | 4 | 20% | 95 |  |
| [door](hardware/stl/door.stl) | 1 | teal | 3 | 100% | 25 |  |
| [back](hardware/stl/back.stl) | 1 | cream | 4 | 40% | 45 |  |
| [rump](hardware/stl/rump.stl) | 1 | cream | 6 | 70% | 11 |  |
| [thigh](hardware/stl/thigh.stl) | 4 | cream | 3 | 15% | 29 |  |
| [thigh lid](hardware/stl/thigh_lid.stl) | 4 | cream | 3 | 100% | 7 |  |
| [shin in](hardware/stl/shin_in.stl) | 4 | cream | 3 | 15% | 14 |  |
| [shin out](hardware/stl/shin_out.stl) | 4 | cream | 3 | 15% | 14 |  |
| [hoof](hardware/stl/hoof.stl) | 4 | lilac | 2 | 10% | 12 |  |
| [sole](hardware/stl/sole.stl) | 4 | lilac | 3 | 100% | 3 |  |
| [joint cap](hardware/stl/joint_cap.stl) | 9 | lilac | 3 | 100% | 3 |  |
| [hip keeper](hardware/stl/hip_keeper.stl) | 4 | cream | 4 | 100% | 2 |  |
| [neck right](hardware/stl/neck_right.stl) | 1 | cream | 4 | 40% | 42 |  |
| [neck left](hardware/stl/neck_left.stl) | 1 | cream | 3 | 15% | 12 |  |
| [mane](hardware/stl/mane.stl) | 1 | teal | 3 | 10% | 8 |  |
| [neck pivot](hardware/stl/neck_pivot.stl) | 1 | lilac | 3 | 100% | 3 |  |
| [head](hardware/stl/head.stl) | 1 | cream | 5 | 35% | 52 |  |
| [head top](hardware/stl/head_top.stl) | 1 | cream | 5 | 60% | 19 |  |
| [tuft](hardware/stl/tuft.stl) | 1 | teal | 3 | 8% | 4 |  |
| [neck collar](hardware/stl/neck_collar.stl) | 1 | cream | 4 | 100% | 4 |  |
| [eye](hardware/stl/eye.stl) | 2 | dark blue | 3 | 100% | 2 |  |
| [forelock](hardware/stl/forelock.stl) | 1 | teal | 3 | 10% | 3 |  |
| [ear left](hardware/stl/ear_left.stl) | 1 | cream | 3 | 20% | 5 |  |
| [ear right](hardware/stl/ear_right.stl) | 1 | cream | 3 | 20% | 5 |  |
| [unicorn horn](hardware/stl/unicorn_horn.stl) | 1 | gold | 3 | 15% | 6 |  |
| [tail](hardware/stl/tail.stl) | 1 | lilac | 4 | 25% | 26 |  |
| [tail cap](hardware/stl/tail_cap.stl) | 1 | teal | 3 | 100% | 2 |  |
| [tail collar](hardware/stl/tail_collar.stl) | 2 | cream | 4 | 100% | 1 |  |

## Build

Follow [docs/ASSEMBLY.md](docs/ASSEMBLY.md). Then put on the program `firmware/unicorn/unicorn.ino` as [SETUP](../../docs/SETUP.md) shows.

| Joint number | Joint | Plug on the servo board | Range | At rest |
|---|---|---|---|---|
| 0 | hip fl | 0 | -20° to 20° | 0° |
| 1 | knee fl | 1 | -48° to 10° | 0° |
| 2 | hip fr | 2 | -20° to 20° | 0° |
| 3 | knee fr | 3 | -48° to 10° | 0° |
| 4 | hip bl | 4 | -20° to 20° | 0° |
| 5 | knee bl | 5 | -10° to 48° | 0° |
| 6 | hip br | 6 | -20° to 20° | 0° |
| 7 | knee br | 7 | -10° to 48° | 0° |
| 8 | nod | 8 | -15° to 40° | 0° |
| 9 | turn | 9 | -40° to 40° | 0° |
| 10 | ears | 10 | -30° to 30° | 0° |
| 11 | tail | 11 | -22° to 22° | 0° |

## Checked so far, on the computer

- In a physics simulation of the finished model it walks, trots, paws, bows and dances without falling over. It is slow: about 35 cm forward over a whole show.
- The front and back hoof on one side always stay about 23 mm apart, so a small finger is not meant to get caught.
- Estimated strength against a 70 N (16 lb) pull, where 2 is the target: head 2.2, leg 2.1, tail 2.1, ear 3.5, horn 2.8, eye 9.6. A 133 N (30 lb) push on the battery door: 4.2. 150 N (34 lb) on its back: 2.7.
- A separate look for hazards found legs and a head that hung on one tiny screw each, and leg motors that could overheat when held. Printed collars carry the pull now, every motor has its own fuse, and the legs rest when it stands.

## Not checked or not certain

- No drop test, no pull test on the knees. It weighs about 1.1 kg, so do the drop test first.
- It is not for sitting or standing on.
- A child who forces a leg can strip its motor's gears.
- Motor and arm sizes are typical ones. Measure yours before you print.

The STEP files in [hardware/step](hardware/step) open in any CAD program. Parts with freely sculpted shapes exist only as STL.
