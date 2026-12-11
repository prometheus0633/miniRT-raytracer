*This project has been created as part of the 42 curriculum by obouchou and sbat.*

# miniRT

A ray tracer written in C. It reads a scene description file and renders it with lighting, shadows and textures, using the MiniLibX graphics library and multiple threads.

## Features

- **Objects:** spheres, planes, cylinders and cones
- **Lighting:** ambient, diffuse and specular (Phong) lighting, with hard shadows and coloured lights
- **Textures:** checkerboard patterns, image textures (`.xpm`) and bump maps
- **Multithreaded rendering:** the image is split across 20 threads
- **Interactive:** move the camera and objects with the keyboard, then re-render
- 33 example scenes in `scenes/`

## Scene file format (`.rt`)

```
A   0.2                 255,255,255          # ambient light: ratio, colour
C   0,0,-20   0,0,1     70                   # camera: position, direction, field of view
L   -10,10,-10   0.8    255,255,255          # light: position, brightness, colour
sp  0,0,0       10      255,0,0              # sphere: centre, diameter, colour
pl  0,-5,0      0,1,0   200,200,200          # plane: point, normal, colour
cy  5,0,5   0,1,0   4   10   0,0,255         # cylinder: centre, axis, diameter, height, colour
```

Cones, textures and bump maps have extra parameters; see the files in `scenes/` for examples.

## Build

miniRT uses the Linux version of [MiniLibX](https://github.com/42Paris/minilibx-linux). Put it in the project folder first:

```bash
sudo apt install libx11-dev libxext-dev zlib1g-dev   # MiniLibX dependencies
git clone https://github.com/42Paris/minilibx-linux.git
make
```

## Usage

```bash
./miniRT scenes/beauty_earth_moon.rt
./miniRT scenes/beauty_cones.rt
```

- **Click** an object to select it
- **Arrow keys** and **W/A/S/D** move the camera or the selected object
- **Esc** or closing the window quits

## How it works

1. **Parsing:** the `.rt` file is validated line by line; any error stops the program with a clear message
2. **Ray casting:** for each pixel, a ray is shot from the camera through the screen
3. **Intersections:** the closest hit is found among all objects, using the maths for each shape (quadratic equations for spheres, cylinders and cones)
4. **Shading:** the colour at the hit point combines ambient, diffuse and specular light; a shadow ray towards each light checks if something blocks it
5. **Textures:** UV coordinates map checker patterns, images and bump maps onto surfaces
6. **Threads:** rows of the image are shared between worker threads to render faster

## What I learned

- The vector maths behind 3D rendering: dot and cross products, normals, reflections
- Solving ray–object intersections, including the cap and side cases of cylinders and cones
- The Phong lighting model and texture mapping
- Splitting work across threads safely, and working on a codebase with a teammate
