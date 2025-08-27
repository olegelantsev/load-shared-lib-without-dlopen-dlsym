# Load shared lib without dynamic linking library

There are 3 ways to use functions from dynamic library:

1. Dynamically link against it
2. Use dynamic library functions like `dlopen`, `dlsym`
3. DIY

This is the DIY option of invoking the function from the dynamic library


![DYI Loader](docs/high-level.png)


Inside you will find:

```
├── Dockerfile       // somewhere to run this experiment
├── main.cpp         // this loads shared-linux.so and invokes "sum" function
├── Makefile         // make
├── README.md
└── shared-linux.cpp // shared library, i.e. function "sum"
```

## How to run

```
make build
./main
```

Here is brief sketch of lookup the symbol in ELF shared library.

![ELF format diagram](docs/elf.png)
