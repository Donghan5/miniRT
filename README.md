# miniRT

A ray tracer in C with MiniLibX. It renders scenes made of spheres, planes, cylinders and cones, and lets you move the camera in real time. 42 team project with pzinurov.

Score: **120/100**

## Features

- Ambient, diffuse and specular lighting, with hard shadows
- Multiple lights
- Mirror reflections, up to 3 bounces
- Checkerboard pattern
- A fast low-quality render and a full-quality render

## Build and run

Linux only. The X11, Xext and zlib development packages are required (`libx11-dev`, `libxext-dev` and `zlib1g-dev` on Debian and Ubuntu). MiniLibX is included.

```bash
make
./miniRT maps/subject.rt
```

| Input | Action |
|---|---|
| `W` `A` `S` `D` or arrow keys | Move the camera |
| Mouse wheel | Move the camera up or down |
| Left or right mouse button, drag | Rotate the view |
| `1` | Toggle low-quality rendering |
| `2` | Toggle full-quality rendering |
| `3` | Toggle reflections |
| `4` | Toggle the checkerboard |
| `Esc` or `Q` | Quit |

## Scene files

A scene is a text file with the `.rt` extension and one element per line:

```
A   0.2          255,255,255
C   -50,0,20     0,0,1        70
L   -40,0,30     0.7          255,255,255
pl  0,0,0        0,1.0,0      255,0,225
sp  0,0,20       20           255,0,0
cy  50.0,0,20.6  0,0,1.0      14.2   21.42   10,0,255
```

| Element | Fields |
|---|---|
| `A` Ambient light | ratio, colour |
| `C` Camera | position, direction, field of view |
| `L` Light | position, brightness, colour |
| `pl` Plane | point, normal, colour |
| `sp` Sphere | centre, diameter, colour |
| `cy` Cylinder | centre, axis, diameter, height, colour |
| `co` Cone | position, axis, diameter, height, colour |

More scenes are available in `maps/`. `error.rt` and `error2.rt` are deliberately invalid.

## Limitations

- The code does not compile as is with GCC 15, which treats the `mlx_hook` callback types as errors.
- Rendering runs on the CPU in a single thread, so full-quality rendering of large scenes is slow.

## Structure

| Path | Content |
|---|---|
| `parsing/` | Scene file parsing and validation |
| `calc_intersections/` | Ray intersections for each shape |
| `calc_light/` | Lighting and shadows |
| `render/` | Ray generation, reflections and drawing |
| `io/`, `info_block/` | Keyboard and mouse input, on-screen information |
| `libft/`, `get_next_line/`, `minilibx-linux/` | Bundled libraries |
