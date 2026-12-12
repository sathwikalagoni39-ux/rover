# Day 0 · Setup checklist

Work through one check at a time. Mark a box only when you see the expected result. The first two sections prepare the first lesson. The remaining sections cover the full setup in the plan.

## 1 · Run C on the Mac

- [ ] In Terminal, run `uname -m` to identify the architecture used by the shell. Expect `arm64` for a native Apple Silicon session. If you see `x86_64`, check About This Mac and whether Terminal runs under Rosetta before choosing downloads.
- [ ] Run `xcode-select -p` to see which Apple developer tools are selected. If none are available, run `xcode-select --install`, finish Apple's installer and check again. [Apple instructions](https://developer.apple.com/documentation/xcode/installing-the-command-line-tools)
- [ ] Check `clang --version`, `git --version` and `make --version`. Clang builds programs, Git remembers changes and Make automates repeat builds.
- [ ] Open the extracted rover folder in [VS Code](https://code.visualstudio.com/). Open Terminal → New Terminal. Follow the [small C experiment](../README.md). Explain which command builds and which command runs.

## 2 · Keep a record

- [ ] Open [Anki](https://apps.ankiweb.net/) and create a Rover deck. Review the [FSRS scheduling settings](https://docs.ankiweb.net/deck-options.html#fsrs) before enabling them, especially if you have other decks. Set up AnkiWeb sync if you want phone reviews. Write your own cards after the lesson.
- [x] Initialize the local repository on main. This copy includes Git history. Run `git log -1 --oneline` to view the last commit and `git status` to see what has changed.
- [ ] Before making your own commits, check `git config user.name` and `git config user.email` locally. Choose an identity you are comfortable publishing. GitHub offers a no-reply address in [email settings](https://github.com/settings/emails).
- [ ] After reviewing the files and author details, publish the repository as rover on GitHub if you want a public portfolio. Verify the README and initial commit on GitHub. This is a separate step from making local commits.

## 3 · Build for a simulated microcontroller

On the Mac, check `brew --version`. If missing, check whether `/opt/homebrew/bin/brew --version` works before installing [Homebrew](https://brew.sh/). Follow the installer's shell setup instructions if needed. Run each install only for missing tools.

- [ ] `brew install cmake ninja python@3.12 qemu cbmc` provides build configuration, a build runner, the project's Python, machine emulation and bounded code analysis. Check with `brew list --versions cmake ninja python@3.12 qemu cbmc`.
- [ ] `brew install --cask gcc-arm-embedded` supplies tools that run on the Mac and produce firmware for another processor. Verify `arm-none-eabi-gcc --version` and `arm-none-eabi-gdb --version`. If GDB is absent, record that separately. The Ubuntu fallback is gdb-multiarch. [Arm package](https://formulae.brew.sh/cask/gcc-arm-embedded)
- [ ] `brew install renode/tap/renode` installs a simulator from [Renode's tap](https://github.com/renode/renode#installation-from-homebrew-tap). Launch `renode`. In its Monitor, enter `s @scripts/single-node/stm32f4_discovery.resc`. The board should load and start without errors. The first run may download demo firmware. Enter `quit` to leave.
- [ ] Install VS Code extensions C/C++, CMake Tools, Cortex-Debug, Python, Jupyter and Remote - SSH. They support editing, building, inspecting firmware, notebooks and connecting to the Linux machine.

## 4 · Simulate motion

From the rover folder, create a separate Python environment. Activation selects this project's Python in the current terminal. Repeat the activation line in each new session. The .gitignore excludes the environment.

```sh
python3.12 -m venv .venv
source .venv/bin/activate
python -m pip install numpy scipy matplotlib jupyter mujoco control python-can cantools
python -c 'import numpy, scipy, matplotlib, mujoco, control, can, cantools; print("Imports OK")'
mjpython -m mujoco.viewer
```

- [ ] Verify imports and open a model in the viewer. For a simple test save the line below as sim/ball.xml and drop it into the viewer. Check that the sphere falls onto the floor when the simulation runs.

```xml
<mujoco><worldbody><geom type="plane" size="2 2 .1"/><body pos="0 0 1"><freejoint/><geom type="sphere" size=".1"/></body></worldbody></mujoco>
```

## 5 · Run Linux tools separately

- [ ] Check the Mac's available memory and storage before allocating resources. In [UTM](https://mac.getutm.app/) choose Virtualize → Linux and use an [Ubuntu 24.04 ARM64 installer](https://cdimage.ubuntu.com/releases/24.04/release/) for Apple Silicon. The plan targets 4 cores, 8 GB memory and at least 80 GB virtual disk if the Mac has room. Install Ubuntu inside the VM. The server image is sufficient for terminal tests. A graphical desktop will be useful for RViz later.
- [ ] Inside Ubuntu check `uname -m` and `cat /etc/os-release` for aarch64 and Ubuntu 24.04. Follow the [ROS 2 Jazzy Ubuntu deb instructions](https://docs.ros.org/en/jazzy/Installation/Ubuntu-Install-Debs.html) through repository setup and desktop installation. This includes the demos used below.
- [ ] Run these commands **in Ubuntu only**. They add development, debugging, timing, navigation and control tools. SSH allows VS Code on your Mac to open the VM. Use shared networking and connect to the VM's local address.

```sh
sudo apt update
sudo apt install build-essential can-utils linux-headers-$(uname -r) gdb-multiarch rt-tests stress-ng trace-cmd python3-can openssh-server
sudo apt install ros-jazzy-navigation2 ros-jazzy-nav2-bringup ros-jazzy-slam-toolbox ros-jazzy-robot-localization ros-jazzy-ros2-control ros-jazzy-ros2-controllers
sudo systemctl enable --now ssh
hostname -I
```

- [ ] From the Mac, connect with VS Code Remote - SSH using your Ubuntu username and the VM's address. Confirm `uname -s` in the remote terminal prints Linux.
- [ ] Open two Ubuntu Bash terminals. In **both**, run `source /opt/ros/jazzy/setup.bash` so each shell can find ROS. In one run `ros2 run demo_nodes_cpp talker`, in the other `ros2 run demo_nodes_cpp listener`. Check that the listener receives the changing numbers. Stop both with Ctrl+C.
- [ ] Test virtual CAN, a simulated vehicle communication bus. In Ubuntu terminal A run the commands below. If vcan0 already exists, skip the add line.

```sh
sudo modprobe vcan
sudo ip link add dev vcan0 type vcan
sudo ip link set up vcan0
candump vcan0
```

In Ubuntu terminal B run `cansend vcan0 123#DEADBEEF`. Look for ID 123 and DE AD BE EF in A. Stop the capture with Ctrl+C. Recreate the virtual interface after a reboot if needed.

## 6 · Browser tools

- [ ] On [Wokwi](https://wokwi.com/) run an STM32 blink example. Connect logic analyzer D0 to the LED's signal pin and GND to ground. Run for several blinks and stop. Open the downloaded VCD in [Surfer](https://app.surfer-project.org/) and check for repeating high and low levels. Keep private data out of public examples.
- [ ] Check access to [Colab](https://colab.research.google.com/) and [Kaggle](https://www.kaggle.com/code) for later GPU work. No training runs are needed today.
