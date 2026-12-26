# kids-toys

**Nine robot toys you can 3D print. They listen, answer with sounds and movements, and never go online.**

Say "walk on" to the unicorn. Teach the puppy a trick. Roar at the dinosaur, and it roars back.

![All nine toys](docs/images/family.jpg)

| | Toy | What it does | Motors |
|---|---|---|---|
| <img src="toys/01-unicorn/docs/toy.jpg" width="170"> | **[Unicorn](toys/01-unicorn)** | Walks, trots, munches and startles like a horse | 12 |
| <img src="toys/02-baby-dragon/docs/toy.jpg" width="170"> | **[Baby dragon](toys/02-baby-dragon)** | Hatches, purrs, blows pretend fire. *Easiest to build* | 3 |
| <img src="toys/03-puppy-trainer/docs/toy.jpg" width="170"> | **[Puppy trainer](toys/03-puppy-trainer)** | Learns the tricks a child pats it for | 7 |
| <img src="toys/04-stompy-dinosaur/docs/toy.jpg" width="170"> | **[Stompy dinosaur](toys/04-stompy-dinosaur)** | Waddles, stomps, answers a roar | 6 |
| <img src="toys/05-story-owl/docs/toy.jpg" width="170"> | **[Story owl](toys/05-story-owl)** | Tells stories, and the child decides what happens | 3 |
| <img src="toys/06-copycat-parrot/docs/toy.jpg" width="170"> | **[Copycat parrot](toys/06-copycat-parrot)** | Repeats what you say in a silly voice | 4 |
| <img src="toys/07-simon-robot/docs/toy.jpg" width="170"> | **[Simon Says robot](toys/07-simon-robot)** | Sees who moved when Simon didn't say so | 4 |
| <img src="toys/08-bedtime-bear/docs/toy.jpg" width="170"> | **[Bedtime bear](toys/08-bedtime-bear)** | Breathes slowly, hums, tells tiny stories | 2 |
| <img src="toys/09-treasure-crab/docs/toy.jpg" width="170"> | **[Treasure crab](toys/09-treasure-crab)** | "Warmer! Colder!" on a treasure hunt | 5 |

> **Status:** all nine have their program, 3D files, films and guides. They were tested in simulation only: **nobody has built one yet**. They are meant for ages 4 and up with an adult nearby. Read [Safety](docs/SAFETY.md) before a child plays with one, and have somebody who knows electronics check your wiring.

## Why they're different

- **Private.** Speech is understood by a $15 board inside the toy. No account, no app, no cloud, no Wi-Fi.
- **Gentle.** Weak little motors, ordinary AA batteries behind screws, no magnets, no lithium.
- **One set of electronics.** Every toy shares the same parts and wiring, so one set can move from toy to toy.
- **Yours to change.** What a toy hears, says and does fits in one short file. Grandma can be the voice of the owl.

## Build one

1. Pick a toy. The [dragon](toys/02-baby-dragon) and the [bear](toys/08-bedtime-bear) are the easiest.
2. Buy the parts: [docs/PARTS.md](docs/PARTS.md), with shop links.
3. Print the files in the toy's `hardware` folder. Use tough PLA or PETG for the outer shells: plain PLA can break into sharp pieces. They were laid out for a small printer (18 cm parts at most).
4. Wire the electronics on the table: [docs/WIRING.md](docs/WIRING.md).
5. Put the program on: [docs/SETUP.md](docs/SETUP.md).
6. Follow the toy's own `docs/ASSEMBLY.md`.
7. Check it: [docs/SAFETY.md](docs/SAFETY.md).

Want to try one first? [Run a toy's real program on your computer](docs/SETUP.md#try-a-toy-without-building-it).

## What's where

```
toys/NN-name/          one folder for each toy, all laid out the same way
  README.md            what it does, what to print, what to buy
  docs/                assembly steps, picture, film
  firmware/            its program, words and voice
  hardware/            stl/ to print, step/ for CAD, 3mf/ the whole toy for a slicer
core/                  the part of the program that all toys share, and the tests
docs/                  parts, wiring, setup and safety for all toys
```

To add a toy, see [CONTRIBUTING.md](CONTRIBUTING.md).

## Credits and license

[Apache-2.0](LICENSE): build them, change them, share them. The animal sounds are computed, not recorded. The spoken lines were made with the open [Kokoro](https://github.com/hexgrad/kokoro) voices. Words are recognized with Espressif's [ESP-SR](https://github.com/espressif/esp-sr), which has its own license.
