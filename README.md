# cube

`cube` is a small C++ OpenGL application that displays a spinning cube.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Run

Windows:

```sh
.\build\Release\cube.exe
```

Ubuntu:

```sh
./build/cube
```

If GLFW is not already installed, CMake will fetch and build GLFW automatically. On Ubuntu, you can also install it with:

```sh
sudo apt install cmake g++ libglfw3-dev libgl1-mesa-dev
```
