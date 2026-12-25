# Adding a toy

1. Copy an existing folder in `toys/`, and give it the next number: `toys/10-my-toy`.
2. Keep the same layout. The tests check it:

```
toys/10-my-toy/
  README.md            what it does, what to print, what to buy
  docs/ASSEMBLY.md     how it goes together, with pictures in docs/
  firmware/my_toy/     my_toy.ino, toy.h, partitions.csv, voice.txt, clips.h
  hardware/stl/        one file for each printed part
  hardware/step/       the same parts for CAD programs
  hardware/3mf/        the whole toy, ready for a slicer
```

3. Nothing outside your toy's folder should need to change. If the shared part in `core/` must, every other toy still has to pass the tests.
4. Run `pytest core/tests`.
5. Follow the rules in [docs/SAFETY.md](docs/SAFETY.md): no magnets, coin cells or lithium batteries, nothing sharp, nothing that traps a finger.
6. Only your own designs, please. No characters from films, games or books.

If you build one, open an issue with a photo. What broke, what your child did with it and what was too hard are the most useful things you can tell us.
