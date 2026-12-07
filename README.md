# Magical Night

A work-in-progress animated scene written in C++ with SFML 3. It started as a way to learn SFML and is growing into a gift for my sister's 5th wedding anniversary.

## Current features

- Pixel-art look: the scene is drawn to a 480x270 render texture and scaled 2x
- Night sky with randomly placed stars and a crescent moon
- Layered mountains drawn with vertex arrays
- Cherry blossom tree built from circle shapes
- Falling petals with random speeds that respawn at the top
- Frame-rate independent movement using delta time (`sf::Clock`)

## Planned

- Parallax mountains
- Two animated characters
- Meteor with an explosion
- Congratulation text

## Built with

- C++17
- SFML 3.0.2 (Graphics, Window, System, Audio), downloaded automatically by CMake

## Build

Requirements: CMake 3.20+, Git and a C++17 compiler (developed with Visual Studio on Windows).
SFML is downloaded automatically by CMake, so no manual setup is needed.

```
git clone https://github.com/WeGh1/MagicalNight.git
cd MagicalNight
cmake -B build
cmake --build build --config Release
```

Run the built executable from the `build` folder (on Windows with Visual Studio: `build\Release\MagicalNight.exe`).

For more details about SFML: https://www.sfml-dev.org/tutorials/

