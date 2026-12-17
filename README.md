# Rover

A simulated two-wheel robot with a small arm. My first milestone is to test the firmware's data handling on my laptop.

## Day 0 · Can I build and run a C program?

This folder is already a local Git repository. Check the latest snapshot with `git log -1 --oneline`.

Open this folder in your editor and read `tools/check.c`. Predict what it will print.
Open a terminal in this folder. Run each line separately. If one fails, stop there.

```sh
pwd
mkdir -p build
cc -std=c17 -Wall -Wextra -Werror tools/check.c -o build/check
./build/check
```

1. `pwd` prints the folder you're working in. It should end in `/rover`.
2. `mkdir -p` creates a folder for generated files. The source stays in `tools/`.
3. The system C compiler (GCC in the Linux workspace or typically Apple Clang on macOS) translates the C source and links it with the library that supplies `puts`. We choose C17, enable two groups of warnings and treat warnings as errors. The name after `-o` is the executable. Silence here usually means the build succeeded.
4. `./` starts from the current folder. Running the executable should print `Rover: C build and run OK`.

**Experiment** — Change just the message in the C file and save. Predict what happens if you run only the last command. Try it. Now repeat the last two commands. What changed on disk between those two runs?

## Where things belong

| Folder | Purpose |
| --- | --- |
| fw/lib | Reusable firmware logic, including Day 1's decoder |
| fw/drivers, fw/app, fw/boot | Device drivers, application and startup code |
| fw/hal | Hardware interfaces for Renode, Wokwi and Linux |
| tests | Checks that compare real results to expected results |
| sim | Models of the physical robot |
| ros | ROS 2 packages |
| tools | Development utilities and Python notebooks |
| docs | Engineering notebook, decisions and test reports |

See [Day 0](docs/setup.md) for the remaining checks and [the notebook](docs/notebook.md) to record an experiment.

## Day 1 · Decode a motor status frame

Run `make test` to check the decoder and `make demo` to read the example.
To try a different reading, give the demo eight hex bytes in transmission order.

```sh
./build/status_demo 9C FF F4 01 F9 02 02 6F
```

This frame reports −1.00 rad/s, 500 mA, −7 °C and an overtemperature flag.
The simulator keeps the status flags independent of the measured values.

| Byte index | Meaning | Sample bytes |
| --- | --- | --- |
| 0–1 | Signed little-endian speed in hundredths of a radian per second | 64 00 |
| 2–3 | Unsigned little-endian current in mA | FA 00 |
| 4 | Signed temperature in °C | 2D |
| 5 | Bits 0, 1 and 2 indicate overcurrent, overtemperature and encoder fault | 05 |
| 6 | Sequence number | 01 |
| 7 | XOR of bytes 0–6 | B7 |

The decoder retains exact integer counts. The demo divides speed by 100 for display.
Use `status_decode_n` when the input length may vary. Check the return code
before consuming the output. An invalid frame leaves the previous data unchanged,
so the caller must avoid treating an old reading as fresh.

### What a passing checksum means

Changing flags from 05 to 07 while keeping B7 causes rejection.
Changing temperature from 2D to 2F as well flips the same bit twice.
The XOR stays B7 and the damaged frame passes. The test suite reproduces both cases.

### Two checks by hand

- `05 02 34 12 17 04 80 B2` gives 2 × 256 + 5 = 517 counts, or +5.17 rad/s.
  Current is 18 × 256 + 52 = 4660 mA, temperature is 23 °C, only the encoder
  flag is set and the counter is 128. Running XOR in hex gives 05, 07, 33, 21, 36, 32, B2.
- `0C FE FE FF F6 05 63 63` gives 254 × 256 + 12 − 65536 = −500 counts, or −5.00 rad/s.
  Current is 65534 mA, temperature is 246 − 256 = −10 °C, flags 0 and 2 are set
  and the counter is 99. Running XOR in hex gives 0C, F2, 0C, F3, 05, 00, 63.
