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
