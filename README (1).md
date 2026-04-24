# 🐝 Buzz Bomber

A classic arcade-style shooter game built in **C++ using SFML**, inspired by the retro *Buzz Bombers* game. Battle waves of bees across 3 increasingly challenging levels, dodge a hummingbird, and manage your spray cans wisely!

---

## 🎮 Gameplay

- **Shoot bees** with your spray gun before they reach the bottom.
- Bees leave behind **honeycombs** when shot — shoot honeycombs to clear the path.
- A **hummingbird** appears after 10 seconds and eats honeycombs for bonus points.
- Manage your **limited spray supply** across 3 canisters (56 sprays each).
- Survive **3 levels** with increasing bee speed and difficulty.

### Controls

| Key | Action |
|-----|--------|
| `←` Arrow | Move player left |
| `→` Arrow | Move player right |
| `Space` | Fire spray bullet |
| Left Click | Navigate menus |

### Scoring

| Event | Points |
|-------|--------|
| Shoot a bee | +100 |
| Hummingbird eats honeycomb (top area) | +1000 |
| Hummingbird eats honeycomb (middle area) | +800 |
| Hummingbird eats honeycomb (lower area) | +500 |

---

## 🛠️ Requirements

Before building, make sure you have the following installed:

- **C++ Compiler** — `g++` (GCC 7+) or `clang++`
- **SFML 2.5+** — Simple and Fast Multimedia Library

### Installing SFML

**Ubuntu / Debian:**
```bash
sudo apt-get install libsfml-dev
```

**macOS (Homebrew):**
```bash
brew install sfml
```

**Windows:**  
Download the SFML SDK from [sfml-dev.org](https://www.sfml-dev.org/download.php) and link it manually or use vcpkg:
```bash
vcpkg install sfml
```

---

## 🚀 Building & Running

### Step 1 — Clone the repository

```bash
git clone https://github.com/YOUR_USERNAME/buzz-bomber.git
cd buzz-bomber
```

### Step 2 — Compile

```bash
g++ buzz.cpp -o buzz-bomber \
    -lsfml-graphics \
    -lsfml-window \
    -lsfml-audio \
    -lsfml-system
```

> **Note:** The executable **must be run from the project root directory** so it can find the `Textures/`, `Music/`, `Sound Effects/`, and `font/` folders.

### Step 3 — Run

```bash
./buzz-bomber
```

> **Windows users:** Use `buzz-bomber.exe` and ensure the SFML `.dll` files are in the same folder as the executable.

---

## 📁 Project Structure

```
buzz-bomber/
├── buzz.cpp                  # Main game source file
├── Textures/                 # Sprite and background images
│   ├── Regular_bee.png       # Bee sprite
│   ├── honeycomb.png         # Honeycomb sprite
│   ├── spray.png             # Player / spray can sprite
│   ├── bullet.png            # Bullet sprite
│   ├── b2.png                # Hummingbird sprite
│   ├── hive.png              # Beehive sprite
│   ├── obstacles.png         # Flower/obstacle sprite
│   ├── bg.jpg                # Start screen background
│   ├── bb.png                # Level 1 background
│   ├── bg2.png               # Level 2 background
│   ├── foggy.png             # Level 3 background
│   ├── FullCan.png           # Full spray canister UI
│   ├── EmptyCan.png          # Empty spray canister UI
│   ├── FirstDown.png         # Spray level indicators
│   └── ...                   # Other UI textures
├── Music/
│   ├── Title.ogg             # Title screen music
│   ├── Forest.ogg            # Level background music
│   ├── Cave.ogg              # Level background music
│   ├── Lava Reef.ogg         # Level background music
│   └── gun.wav               # Gunfire sound effect
├── Sound Effects/
│   ├── fire.wav              # Fire sound
│   ├── hit.wav               # Hit sound
│   └── Obstacle.wav          # Obstacle sound
├── font/
│   └── F.otf                 # Primary game font
└── fonts2/
    └── f2.ttf                # Title screen font
```

---

## 🎯 Game Levels

| Level | Background | Bees | Bee Speed |
|-------|-----------|------|-----------|
| 1 | Forest / meadow | 20 max | Normal |
| 2 | Open sky | 40 max | 1.5× faster |
| 3 | Foggy / dark | 50 max | 2× faster |

---

## ⚠️ Known Issues / Notes

- The executable must be launched from the **project root directory** (where `buzz.cpp` lives), not from inside a subfolder, otherwise asset loading will fail.
- On macOS, you may need to allow the app through **System Preferences → Security & Privacy** on first run.
- Spray canister count is fixed at **3 canisters × 56 sprays = 168 total shots** per run.

---

## 👤 Author

**Mughees**  
Student ID: `24I-0573`  
Built as a Programming Fundamentals course project using SFML.

---

## 📜 License

This project is for educational purposes. Music and sound assets are credited to their respective owners.
