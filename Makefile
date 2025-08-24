CXX = g++
CXXFLAGS = -Wall -Wextra -O2 -fPIC
LDFLAGS = 
SRC = main.cpp
LIBSRC = shared-linux.cpp
LIBOBJ = shared-linux.o
LIBSO = shared-linux.so
TARGET = main

all: $(LIBSO) $(TARGET)

$(LIBOBJ): $(LIBSRC)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(LIBSO): $(LIBOBJ)
	$(CXX) -shared -o $@ $^

$(TARGET): $(SRC) $(LIBSO)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LIBSO)

clean:
	rm -f $(LIBOBJ) $(LIBSO) $(TARGET)

run: $(TARGET)
	./$(TARGET)

build: all

docker-build:
	docker build -t fpic-image .

docker-run:
	docker run --rm -it -v "$(PWD):$(PWD)" --workdir "$(PWD)" fpic-image

.PHONY: all clean run build docker-build docker-run
