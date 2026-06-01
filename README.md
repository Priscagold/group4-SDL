# Group 4 SDL Gallery Wall

A C++ and SDL2 application that renders a 2D digital art gallery. It dynamically draws a brick wall background and places custom 3D golden frames around high-resolution scene textures.

## 🛠️ Prerequisites
* **Compiler:** `g++` (MinGW configured for C++17)
* **Libraries:** `SDL2` and `SDL2_image`

## 📁 File Setup
Make sure your folder contains your image assets and dependencies next to your source file:
* `main.cpp`
* `scene1-destruction.png`
* `scene2-renewal.png`
* `dodecahedron.png`

## 💻 How to Compile and Run

Open your terminal in the project directory and run:

```bash
g++ main.cpp -o wall.exe -lSDL2main -lSDL2 -lSDL2_image -std=c++17 && .\wall.exe
