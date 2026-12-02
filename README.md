# My Duck Hunt

A small arcade game built in C with CSFML for an Epitech Barcelona project. I worked on sprite animation, moving targets, mouse input and error handling. The game separates the main loop and event handling from asset-specific code.

## Techniques covered

- CSFML event handling for mouse input.
- Sprite animation, moving targets, and separation of the game loop from asset handling.

## Build and run

You need `make`, `clang` and the CSFML development libraries for graphics, windowing, system and audio.

From the repository root:

```sh
make
./test
```

The build places the `test` executable in the repository root. Run it from there so the game can find the bundled `assets/` directory.

## Implementation overview

The code is split into game setup, event handling, the main loop, and asset-specific modules. Those modules handle the ducks, dog, target, score display, background, and sound. The game uses CSFML for graphics, input, and audio.
