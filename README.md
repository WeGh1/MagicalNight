# Magical Night
![Demo](assets/capture_1.gif)

![Demo2](assets/capture_20214.gif)
Magical Night is a work-in-progress 2D pixel-art project written in C++ using SFML 3.

Originally created as a way to learn C++ and SFML, the project has grown into something more personal: a small animated world that I want to keep developing and improving over time. It started as a gift for my sister's 5th wedding anniversary, but I now see it as a long-term creative project.

My goal is to gradually turn this simple scene into a beautiful, atmospheric pixel-art experience with animated elements, seasonal changes, custom artwork, and its own visual identity.

## Current Features

- Pixel-art rendering — the scene is rendered at a virtual resolution of 480×270 and scaled up to 960×540.

- Night sky — randomly positioned stars and a crescent moon.

- Star glow — animated changes in star brightness using alpha transparency.

- Layered mountains — created using SFML vertex arrays.

- Cherry blossom tree — built from SFML circle shapes.

- Falling petals — petals move with randomized speeds and return to their starting positions after falling.

- Delta-time movement — animations use sf::Clock to keep movement independent of frame rate.

- Modular updates — individual animation logic, such as petal movement, is separated into dedicated functions.


## Planned Features

The project is still evolving. These are some of the ideas I want to explore and implement in the future.


## Animation Improvements

- Experiment with radius-based star pulsation while preserving the pixel-art look.

- Improve the visual quality and smoothness of existing animations.

- Add more atmospheric effects and small environmental details.


## Seasonal Changes

Introduce different seasons that change the appearance and atmosphere of the scene:

- Spring — a blooming cherry blossom tree with pink flowers and falling petals.

- Summer — lush green foliage and warmer colors.

- Autumn — warm orange and red colors, with falling leaves.

- Winter — a cherry tree without leaves, a colder color palette, and a quiet winter atmosphere.

The goal is to make the world feel alive and visually different throughout the seasons.


## Custom Artwork and Textures

- Gradually replace basic geometric shapes, such as circles and other SFML primitives, with custom-drawn pixel-art assets.

- Planned improvements include:

- Hand-drawn textures for trees, branches, leaves, flowers, and other objects.

- Custom pixel-art landscapes, mountains, and environmental details.

- More detailed visual effects and lighting.

- Consistent artwork and color palettes across all seasons.


## Additional Scene Elements

- Parallax mountain layers.

- Two animated pixel-art characters.

- A meteor with an explosion effect.

- Small fireworks and other atmospheric effects.

- Congratulatory text.


## Build With

- C++17

- SFML 3.0.2 — Graphics, Window, System.

- CMake — project configuration and dependency management.

- Git — version control.

SFML is downloaded automatically through CMake, so no manual installation is required.


## Build

Requirements

- CMake 3.20 or newer.

- Git.

A C++17-compatible compiler.

The project is currently developed on Windows using Visual Studio.

1) Clone the repository
```
git clone https://github.com/WeGh1/MagicalNight.git
cd MagicalNight
```
2) Configure and build
```
cmake -B build
cmake --build build --config Release
```

On Windows with Visual Studio, the executable can be found at:

build\Release\MagicalNight.exe

## Development

Magical Night is an ongoing personal project and a way to improve my C++ programming skills while building something meaningful.

I plan to keep expanding it, experimenting with animations, learning more about graphics programming, and gradually replacing temporary geometric shapes with original pixel-art assets.

This is just the beginning.