*This project has been created as part of the 42 curriculum by tbaricau*

# scop

## Description

The goal of this project is to render a 3D object in a window using OpenGL.

## Instructions

Install the dependencies and create the virtual environment

```bash
make install
```

Delete the virtual environment

```bash
make uninstall
```

Build the project

```bash
make
```

Clean build files

```bash
make clean
```

Clean build files and executable

```bash
make fclean
```

Clean and rebuild the project

```bash
make re
```

## Usage

Get help

```bash
./scop -h
```

Run with custom object and texture

```bash
./scop <object_file_path> <texture_file_path>
```

Run 42.obj

```bash
make run-42
```

Run teapot.obj

```bash
make run-teapot
```

Run teapot2.obj

```bash
make run-teapot2
```

Run dragon.obj

```bash
make run-dragon
```

Run Tiger_I.obj

```bash
make run-tiger
```

## Commands

- `W/S`: Move forward/backward
- `A/D`: Move left/right
- `Q/E`: Move down/up
- `Space`: Apply/disapply the texture
- `Return`: Switch between polygon and wireframe render mode
- `Escape`: Close the window
