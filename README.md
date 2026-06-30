# 🌀 3D Wormhole Visualization

A real-time 3D visualization of a **wormhole** (Einstein-Rosen bridge) built with **C++** and **Raylib**.  
Explore the curvature of spacetime around a massive object with interactive camera controls.

---

## 🎮 Features

- **3D spacetime visualization** — flat spacetime + warped wormhole geometry
- **Dynamic animation** — wormhole pulses and warps in real-time
- **Interactive camera** — orbit around the wormhole using arrow keys
- **Spacetime curvature** — visualizes the warping effect of a massive object
- **Smooth 60 FPS rendering** — real-time performance

---

## 🛠️ Technologies Used

- **C++** — core logic
- **Raylib** — 3D rendering, camera controls, input handling

---

## 🚀 How to Build

### Requirements

Install Raylib:

```bash
# Ubuntu / Debian
sudo apt install libraylib-dev'''

# Or build from source
git clone https://github.com/raysan5/raylib.git
cd raylib
mkdir build && cd build
cmake ..
make
sudo make install

### Compile

g++ -o wormhole wormhole.cpp \
    -lraylib -lm -lpthread -ldl -lrt -lX11

### Run

./wormhole
