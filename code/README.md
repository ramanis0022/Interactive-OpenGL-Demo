# A10 Presentation: Grid-Based Area Lighting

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
