# Interactive OpenGL Graphics and Lighting Demo

## What the project does

This is an interactive C++ 3D graphics project built with OpenGL. It renders geometric and textured models, with camera controls, multiple projection modes, and lighting shaders. The presentation scene demonstrates an area light approximation by combining a 3 x 3 grid of point lights to produce softer illumination on scanned models.

## Requirements to run

- A C++20 compiler (the Makefile defaults to `g++`) and `make`.
- OpenGL 3.3 support and a working graphics driver.
- The development libraries for GLEW, GLFW, and Assimp.
- The included `models/` assets and shader files.

Build and launch from this `code/` directory so the relative shader and model paths resolve:

```sh
make
./Main.out
```

## What changed

The original project commit history shows the code developing from basic OpenGL setup and primitive shapes into an interactive 3D renderer. Major additions include:

- A scene and mesh system, plus custom vector, matrix, and transform classes.
- A controllable camera with mouse and keyboard input and multiple projection modes.
- Imported 3D models, textured meshes, and material support.
- Phong lighting with directional, point, and spot lights.
- A presentation scene that approximates an area light with a 3 x 3 grid of point lights.

See the [commit list below](#commit-history) for the development timeline.

## What was added

I added a separate presentation scene that approximates an area light using a 3 x 3 grid of point lights. The scene usese three models of my cat that I scanned with my phone. With no ambient light the softer shadows of the area light are best seen on the far right model as that was scannned in the most neutral lighting.

The new scene is selected in `initScene()` in `Main.cpp`. The original `MyScene` remains the same and is still available from `MyScene.cpp`.

## How it works

`MyScenePresentation.cpp` adds three rows and three columns of point lights. The grid spans X positions `-2.5`, `0`, and `2.5`, and Y positions `13`, `15`, and `17`, while Z remains `8`. This places the grid above and in front of the models.

All nine grid lights use the same intensity and attenuation coefficients. `Phong.frag` evaluates every active light with the same diffuse and specular calculations used for ordinary point lights, then sums them. The overlapping falloff from the multiple close by lights produces the softer and wider appearance of an area light without actually adding an entire new light type.

The scene checks `getNumLights() < MAX_LIGHTS` before adding each grid position. Its three  meshes are arranged at slightly different locations so that differences in illumination across their surfaces are more easily visible.

## Where to look

- `MyScenePresentation.cpp` — scene layout and 3 x 3 area-light grid.
- `MyScenePresentation.hpp` — declaration of the presentation scene.
- `Main.cpp` — `initScene()` selects `MyScenePresentation`.
- `LightSource.cpp` — point-light position, intensity, and attenuation uniform setup.
- `Scene.cpp` — sends ambient intensity and all active lights to the lighting shader.
- `TexturedMesh.cpp` — loads the OBJ geometry and texture.
- `Phong.vert` — computes model-view position and normal vectors.
- `Phong.frag` — accumulates diffuse and specular lighting from every active light.

## Why it's interesting

A real area light is a continuous surface, but this project only had directional, point, and spot lights. The grid approximation shows how several light sources can be combined to emulate soft illumination and gradual variation across a textured object.
It's interesting to see how advanced effects can be built from simpler pieces

## Resources

- Learn OpenGL, "Basic Lighting": <https://learnopengl.com/Lighting/Basic-Lighting>
- Learn OpenGL, "Light Casters": <https://learnopengl.com/Lighting/Light-casters>

## Commit history

The original repository is private, so its commit history is listed here.

| Date | Commit | Subject |
| --- | --- | --- |
| 2026-12-08 | `f994e86` | Updated ReadMe |
| 2026-12-08 | `97a05db` | Added cat |
| 2026-12-08 | `d9e17e4` | test |
| 2026-12-03 | `33f5d8c` | Area Light |
| 2026-12-03 | `bf63d07` | Textured Shading |
| 2026-12-03 | `8a5fad0` | Textured Meshes |
| 2026-12-03 | `061bb62` | A10 setup |
| 2026-11-30 | `f5fabe3` | a09 |
| 2026-11-18 | `1d7c73b` | A09 setup |
| 2026-11-18 | `ef80223` | Making some more meshes |
| 2026-11-18 | `2c8785a` | Importing Models |
| 2026-11-18 | `dd5096a` | Fixed black screen |
| 2026-11-18 | `2febbf4` | no errors in myscene |
| 2026-11-18 | `61e79df` | No errors |
| 2026-11-18 | `f9ff929` | Clean up scene.cpp |
| 2026-11-18 | `29bd5a4` | a08 |
| 2026-11-12 | `f39c14b` | Projection Control 2 |
| 2026-11-12 | `93c3c4f` | Projection Control |
| 2026-11-12 | `ee3e5ae` | Goodbye GLM 2 |
| 2026-11-12 | `536ca80` | Goodbye GLM |
| 2026-11-11 | `c0ad318` | setup |
| 2026-11-05 | `a4136d2` | Reversed mouse up |
| 2026-11-05 | `d93039a` | Mesh Controls |
| 2026-11-05 | `a448ceb` | Scene Updates |
| 2026-11-05 | `b79bf32` | Mesh Updates |
| 2026-11-05 | `a2ed452` | Mouse Controls |
| 2026-11-05 | `56edbee` | MouseBuffer |
| 2026-11-05 | `3883d6e` | Camera Changes |
| 2026-11-05 | `67ff426` | Transform Class |
| 2026-10-21 | `d584e53` | Setup |
| 2026-10-21 | `83ea224` | Upgrading Camera |
| 2026-10-21 | `c18d57b` | Matrix Class |
| 2026-10-21 | `b06ea71` | Matrix Tests |
| 2026-10-08 | `548e976` | Setup 2 |
| 2026-10-08 | `8c73ac1` | Setup |
| 2026-10-07 | `0fd90d8` | Keybuffer |
| 2026-10-07 | `a6fa413` | Better Movement 1 |
| 2026-10-07 | `920b592` | Using Vector3 |
| 2026-10-07 | `70718ca` | Vector3 Class |
| 2026-10-07 | `0f7982f` | Vector Tests |
| 2026-09-30 | `6deed17` | Started vector tests |
| 2026-09-30 | `4f23dcb` | A04 Setup |
| 2026-09-24 | `a60192f` | Changed makefile |
| 2026-09-24 | `fdd744e` | A03 |
| 2026-09-24 | `1859e00` | More Camera Commands |
| 2026-09-24 | `9c27088` | Moving Responsibility for the Projection Matrix |
| 2026-09-24 | `f30339c` | Using the Camera Class |
| 2026-09-24 | `af9b62f` | The Camera Class |
| 2026-09-24 | `2b078ae` | A03 Setup |
| 2026-09-17 | `9458edc` | Designing your own scene |
| 2026-09-17 | `e1fc330` | Designing your own scene |
| 2026-09-17 | `2ebd15b` | Basic Shapes |
| 2026-09-17 | `f892b31` | MyScene |
| 2026-09-17 | `d8eaba3` | make handin.zip |
| 2026-09-17 | `a57c21f` | Scene Class |
| 2026-09-03 | `dad63a0` | Final |
| 2026-09-02 | `0ffe437` | End of lab 9/2 |
| 2026-09-02 | `9bc096a` | Interleaved points |
| 2026-09-02 | `9b1adf6` | Fixed file org |
| 2026-09-02 | `2f630b3` | Camera movement |
| 2026-09-02 | `6ec5092` | new lab |
| 2026-09-01 | `7ac16f6` | rough comments and test code removed |
| 2026-09-01 | `b84d75d` | with rough comments |
| 2026-09-01 | `b36ddda` | extra shape drawn |
| 2026-09-01 | `d63a41a` | to test at lab |
| 2026-08-28 | `27c06e1` | new shape not visible |
| 2026-08-27 | `65a767a` | updated main |
| 2026-08-26 | `03ac82c` | with makefile and ignore |
| 2026-08-26 | `5547c97` | with makefile |
| 2026-08-26 | `b1e80ac` | Initial |
| 2026-08-25 | `8df2ce7` | Initial commit |
