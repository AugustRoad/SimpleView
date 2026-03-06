# SimpleView

A modern 3D graphics visualization engine built with C++ and OpenGL for my computer graphics class

## Overview

SimpleView is an interactive 3D rendering application featuring dynamic scene composition, shader-based rendering, and various geometric primitives. The project demonstrates fundamental computer graphics concepts including transformations, lighting, camera management, and surface rendering.

## Features

- **3D Objects**: Cube, Pyramid, House, Sphere, and Bezier curve rendering
- **Shader Support**: GLSL vertex and fragment shaders for advanced rendering
- **Camera System**: Configurable perspective camera with standard view controls
- **Lighting Model**: Phong-style lighting with customizable light sources
- **Surface Rendering**: Support for parametric surfaces and texture mapping
- **Interactive Menu**: Real-time scene control and parameter adjustment
- **Solar System Simulation**: Animated celestial bodies demonstration

## Architecture

- **src/**: Core graphics system and scene objects
  - `Camera.cpp/hpp`: View management and perspective projection
  - `Light.cpp/hpp`: Lighting calculations and effects
  - `Shape.cpp/hpp`: Base class for all drawable objects
  - `Matrix.cpp/hpp`, `Vector.cpp/hpp`: Mathematical utilities
  - **curve/**: Bezier curve implementation
  - **surface/**: Surface rendering (RBM - Recursive B-Spline Meshes)
  - **solar/**: Solar system scene objects (Sun, planets, orbits)
- **shader/**: GLSL shader programs
- **texture/**: Image resources for texture mapping

## Command line compile

Use the following make commands to build, run, and clean the SimpleView project. 

~~~
make
make run
make clean
~~~


