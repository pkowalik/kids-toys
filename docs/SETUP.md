# Putting the program on a toy

You need a computer, a USB-C cable and about half an hour the first time.

## 1. Install (once)

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **File > Preferences**, add this to "Additional boards manager URLs":
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. In **Tools > Board > Boards Manager**, install **esp32 by Espressif**, version **3.3.8**. Version 4.0.0 doesn't include the speech model, so the toy would be deaf.
4. In the Library Manager, install **Adafruit NeoPixel**.
5. Download this project (green **Code** button > **Download ZIP**) and unpack it.
6. Copy the folder `core/KidsToys` into your `Documents/Arduino/libraries` folder.

## 2. Upload

1. Open the toy's program, for example `toys/01-unicorn/firmware/unicorn/unicorn.ino`.
2. Under **Tools**, choose:

| Setting | Choice |
|---|---|
| Board | ESP32S3 Dev Module |
| USB CDC On Boot | Enabled |
| Flash Size | 8MB |
| Partition Scheme | Custom |
| PSRAM | OPI PSRAM |

3. **Take the AA batteries out.** Plug the brain into the computer. Hold its reset button about 2 seconds until the green light comes on, then let go.
4. Choose its port under **Tools > Port** and press **Upload**.

## 3. Upload the speech model (once for each brain)

The model that understands words is a separate file. In a terminal, with [esptool](https://docs.espressif.com/projects/esptool/) (`pip install esptool`):

```
esptool --chip esp32s3 write-flash 0x410000 srmodels.bin
```

The Arduino IDE already downloaded `srmodels.bin`. Search your computer for it, and take the one inside a folder called `esp32s3-libs`.

Press reset. The Serial Monitor (115200) should say `motors ok, sound ok, ears ok`.

## 4. Center the motors, before you screw on any arm

Do this with every motor on the table, plugged into the servo board, batteries in:

1. Open the Serial Monitor and type `home`. Every motor turns to its resting place.
2. Now push each plastic arm on the way the toy's assembly page shows.
3. Test one joint at a time: `j 0 10` moves joint 0 to 10 degrees. Use the joint numbers on the toy's page.
4. If a joint sits a little off, find the correction with `t 0 3` (3 degrees more). Then add `toy.trim(0, 3);` to `setup()`, above `kt::start`.

You can also pretend to speak: `p hello unicorn`.

## Try a toy without building it

With a C++ compiler (Linux, Mac, or WSL on Windows):

```
core/pc/build.sh toys/01-unicorn /tmp/unicorn
printf '3 hear walk on\n9 touch 0\n15 end\n' > play.txt
/tmp/unicorn play.txt moves.csv sound.wav
```

It runs the toy's real program, prints what it does and saves its sounds.

## Change what it says or does

- **Words it listens for:** the `..._PHRASES` list in the toy's `toy.h`. Two or more syllables work best.
- **What it says:** edit `voice.txt`, then run `core/voices/make_clips.py`. Or record your own voice as a WAV file with the same name: grandma can be the owl.
- **What it does:** each reaction in `toy.h` is a list like `mv(500, HEAD, 14, 400)`: after 500 ms, move the head to 14 degrees, taking 400 ms.
