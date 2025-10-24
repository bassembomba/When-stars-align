# 🚀 When Stars Align

A small, captivating OpenGL + GLUT game in C / C++ — "When Stars Align" invites you into a cozy, starry playground where celestial objects come to life. Built with classic OpenGL, GLUT and texture helpers (stb_image), this project is perfect for retro-graphics lovers, students learning graphics programming, or anyone who wants a fast, offline demo to explore.

[![C](https://img.shields.io/badge/C-68%25-00599C?logo=c&logoColor=white&style=for-the-badge)](https://en.wikipedia.org/wiki/C_(programming_language))
[![C++](https://img.shields.io/badge/C++-31%25-00599C?logo=c%2B%2B&logoColor=white&style=for-the-badge)](https://isocpp.org/)
[![OpenGL](https://img.shields.io/badge/OpenGL-graphics-orange?logo=opengl&logoColor=white&style=for-the-badge)](https://www.opengl.org/)
[![GLUT](https://img.shields.io/badge/GLUT-utility-lightgrey?style=for-the-badge)](https://www.opengl.org/resources/libraries/glut/)
[![stb_image](https://img.shields.io/badge/stb__image-textures-blue?style=for-the-badge)](https://github.com/nothings/stb)

Quick snapshot:
- Languages: C (core) & C++ (helpers)
- Tech: OpenGL, GLUT/freeglut, GLEW, stb_image for textures
- Assets: planetary textures, HUD art, models (3DS loader present)

Why you'll enjoy it
- Instant desktop nostalgia: classic OpenGL rendering with textured planets and HUD.
- Hands-on graphics code: great for learning how textures, mesh loading, and simple game loops work.
- Tiny, standalone, and fast — clone and run in minutes.

## Screenshots:
![WhatsApp Image 2025-10-24 at 5 16 38 PM](https://github.com/user-attachments/assets/0c1e6ed9-8ef0-4fd9-b592-443c7946bc82)

![WhatsApp Image 2025-10-24 at 5 16 38 PM (1)](https://github.com/user-attachments/assets/8bf479ef-f94b-40f6-9c23-6fa452e11c20)


Playtime — how to build & run (Linux)
1. Install dependencies:
   - Debian/Ubuntu: sudo apt-get install build-essential libgl1-mesa-dev libglu1-mesa-dev freeglut3-dev libglew-dev
2. Compile:
   - From repo root:
     g++ *.cpp -o WhenStarsAlign -lGLEW -lGL -lGLU -lglut
     (If the project contains separate compilation needs, replace with a matching compile line or provide a Makefile.)
3. Run:
   - ./WhenStarsAlign

macOS (with Homebrew)
1. Install: brew install freeglut glew
2. Compile (example):
   clang++ *.cpp -o WhenStarsAlign -framework OpenGL -framework GLUT -lGLEW

Windows (MinGW/Visual Studio)
- Use an environment that provides GLUT/freeglut and GLEW. In MinGW you’ll link against glut32, glew32 and opengl32 (adjust compile flags and paths). Visual Studio users can create a Win32 Console project and add the source files, include directories, and link libraries.

What’s in the repository (high level)
- C/C++ headers & sources: OpenGLMeshLoader.cpp, GLTexture.h, Model_3DS.h, TextureBuilder.h, stb_image.h, etc.
- Shaders / helpers: (if present in the tree)
- Visual assets: background.jpg, planet1.jpg, earth.jpg, mars.jpg, tatooine.jpg, hud.jpg, tatooine.wav
- models/ — 3D assets folder
- Platform headers included: glut.h, glew.h, glaux.h (note: these are present as headers in the repo)

Controls & tips
- Controls are typical for small OpenGL demos (keyboard + mouse). If you can’t find specific controls, try:
  - Arrow keys / WASD — movement/selection
  - Space — action / align / shoot
  - Mouse — aim / interact
- Check the source (main game loop and input handlers) to see precise key mappings — it’s a great way to learn.

Developer notes & ideas
- Uses stb_image for convenient texture loading; GLEW for modern GL extension handling; GLUT for window + input.
- The repo includes a 3DS model loader (Model_3DS.h / OpenGLMeshLoader.cpp) — helpful for experimenting with simple meshes.

Troubleshooting
- Missing headers? Install dev packages (freeglut3-dev, libglew-dev, libgl1-mesa-dev).
- Linking errors? Confirm library flags and order (e.g., -lGLEW before -lGL).
- On macOS, prefer frameworks (OpenGL/GLUT) and ensure Homebrew libs are found.

Contributing & sharing
- Love this demo and want to extend it? Fork it, add a Makefile/CMake, improve input, add levels, or integrate a minimal sound engine.
- Star the repo if it sparked an idea ⭐
