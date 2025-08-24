# Load shared lib without dynamic linking library

Inside

```
├── Dockerfile       // somewhere to run this experiment
├── main.cpp         // this loads shared-linux.so and invokes "sum" function
├── Makefile         // make
├── README.md
└── shared-linux.cpp // shared library, i.e. function "sum"
```
