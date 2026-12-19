# Bitmap app

Simple app that can parse bitmaps

## Prepare

under wsl:
```shell
sudo apt install cmake gcc clang clang-tools gdb build-essential 
```

under mac with brew:
```shell
```

## Build & run

For build from shell, check that your c++ compiler and make system has modules support!

```shell
cd bitmap
cmake -DCMAKE_MAKE_PROGRAM=$(which ninja) -DCMAKE_CXX_COMPILER=$(which clang++) -G Ninja -S . -B build
```

Run:

```shell
cmake --build build && ./build/bitmap images/lena.bmp
```

## Docker

build:

```shell
docker build -t practice/bitmap .
```

run:

```shell
docker run --rm -v $(pwd)/images:/app/images practice/bitmap images/Rufous-Hummingbird.bmp
```