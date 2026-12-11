# Computer Graphics Transformations

A C/OpenGL coursework project exploring vertex transformations, polygon clipping, and tessellation.

## Build

The included Makefile defines the `tre` target. Building requires GCC, Make, and OpenGL, GLU, and GLUT development libraries.

```sh
make
```

## Project layout

- `transformations.c` implements geometric transformations.
- `clipping.c` handles polygon clipping.
- `tessellation.c` contains polygon tessellation logic.
