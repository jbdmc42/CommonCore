*This project has been created as part of the 42 curriculum by joaobarb, jpaulo-b.*

# miniRT

## Description

miniRT is a small CPU ray tracer written in C. It reads a scene description from a `.rt` file, builds a scene containing a camera, lights, and geometric objects, then renders the scene in an 800 × 600 MiniLibX window.

The renderer generates one ray for each pixel, finds the nearest visible object, and shades the hit using the scene's ambient and point-light contributions. It supports spheres, planes, and finite cylinders with end caps, as well as hard shadows. While the window is open, the camera, light, and selected objects can be transformed interactively.

### Program flow

```text
main()                                      miniRT/src/main.c
 ├─ input_validation()                     miniRT/src/input_validation/extension.c
 └─ program_execution()                    miniRT/src/program_execution/body.c
     ├─ initialize_program()               miniRT/src/program_execution/initialization.c
     │   └─ initialize MiniLibX, window, and image
     ├─ parse_scene()                      miniRT/src/parser/scene_parser.c
     │   ├─ check required A, C, and L entries
     │   ├─ count objects and allocate the object array
     │   ├─ extract_ambient/camera/light()  miniRT/src/parser/extract_scene.c
     │   └─ extract_plane/sphere/cylinder() miniRT/src/parser/extract_objs.c
     ├─ render_scene()                     miniRT/src/program_execution/scene_renderer.c
         ├─ render_image()                 miniRT/src/program_execution/image_renderer.c
         │   └─ for every pixel:
         │       ├─ camera_ray_for_pixel() miniRT/src/program_execution/camera_rays.c
         │       ├─ intersect_scene()      miniRT/src/program_execution/intersect_scene.c
         │       │   ├─ sphere/plane tests miniRT/src/program_execution/intersect.c
         │       │   └─ cylinder test      miniRT/src/program_execution/intersect_cylinder.c
         │       └─ shade_hit()            miniRT/src/program_execution/lighting.c
         └─ MiniLibX event loop
             └─ key_hook() → apply_transform_key()
                 ├─ select_object()        miniRT/src/program_execution/selection.c
                 ├─ translate/rotate       miniRT/src/program_execution/movement.c
                 │                           miniRT/src/program_execution/rotation.c
                 ├─ resize_object()        miniRT/src/program_execution/resize.c
                 └─ render_image() again after a change
     └─ free_objects()                     miniRT/src/cleanup/free.c
```

The vector operations used by ray generation, intersections, lighting, and transformations are in `miniRT/src/tools/vector_math1.c` and `miniRT/src/tools/vector_math2.c`. Numeric scene values are read by `miniRT/src/tools/ft_def_atod.c` and `miniRT/src/tools/ft_def_atoi.c`.

### Scene file format

Pass a `.rt` scene file as the sole command-line argument. Each entry is written on its own line; vector and color components are comma-separated. A scene requires exactly one ambient (`A`), camera (`C`), and point light (`L`) entry. Objects are optional and can be repeated.

| Identifier | Values |
| --- | --- |
| `A` | ambient-light ratio, RGB color |
| `C` | camera position, camera orientation, field of view in degrees |
| `L` | light position, brightness ratio, RGB color |
| `sp` | sphere center, diameter, RGB color |
| `pl` | point on plane, plane normal, RGB color |
| `cy` | cylinder center, axis orientation, diameter, height, RGB color |

For example:

```text
A 0.2 255,255,255
C 0,0,0 0,0,1 70
L 10,10,0 0.7 255,255,255
sp 0,0,20 5 255,0,0
pl 0,-3,0 0,1,0 200,200,200
cy 2,0,10 0,1,0 2 5 0,0,255
```

The `miniRT/scenes/` directory contains sample scenes and parser-test inputs. `miniRT/scenes/scene01.rt` is a compact starting example.

### Interactive controls

- **Tab** cycles the transformation target: camera → light → object.
- In **camera** or **object** mode, **W/A/S/D** move along the Y/X axes and **R/F** move along the Z axis. For the camera these keys move the camera position; for an object they move the selected object.
- **Arrow keys** and **Q/E** rotate the camera orientation, or a selected plane/cylinder orientation in object mode. Spheres have no orientation to rotate.
- In **object** mode, **1–9** select an object by its order in the scene. Brackets, braces, comma/period, minus/equals, and keypad minus/plus cycle through objects.
- In **object** mode, **T/G** increase/decrease a sphere or cylinder diameter. **Y/H** increase/decrease a cylinder height.
- **Escape** closes the window.

## Instructions

### Requirements

- A C compiler supporting GNU C17 and `make`.
- An X11 display/server and the X11 development libraries (`libX11`, `libXext`) and zlib development files (`zlib`).
- The project’s Makefile builds its bundled Get Next Line, libft, and MiniLibX dependencies.

On Debian/Ubuntu, the system packages are commonly available as:

```sh
sudo apt install build-essential libx11-dev libxext-dev zlib1g-dev
```

### Build and run

From the repository root:

```sh
cd miniRT
make
./miniRT scenes/scene01.rt
```

Use any valid `.rt` scene path as the argument. The application opens a MiniLibX window and renders the scene there.

Useful Make targets:

```sh
make clean    # remove project and dependency object files
make fclean   # remove the executable and run the dependency clean targets
make re       # clean fully, then rebuild
```

## Resources

- [42 miniRT subject](https://42-cursus.gitbook.io/guide/rank-04/minirt) — project goals and scene-format context.
- [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html) — ray generation, intersections, and shading concepts.
- [Scratchapixel: Ray Tracing](https://www.scratchapixel.com/) — explanations of camera rays, geometric intersections, and lighting.
- [X.Org Xlib documentation](https://www.x.org/releases/current/doc/libX11/libX11/libX11.html) — background on the X11 window system used by MiniLibX on Linux.
- [MiniLibX](https://github.com/42Paris/minilibx-linux) — the 42 graphics library used to create the window, image, and event loop.

**AI use:** AI assistance was used for this documentation task to inspect the project files, summarize the program flow and controls, and draft this README. It was not used to change the ray-tracing implementation as part of this task.
