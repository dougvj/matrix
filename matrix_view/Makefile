HEADERS=matrix_file.h renderer.h sdl_view.h
SOURCES=main.cpp matrix_file.c renderer.c sdl_view.c
OBJECTS=main.o matrix_file.o renderer.o sdl_view.o

OPENCL=0
CLANG=0
DEBUG=1

CFLAGS=-c -std=gnu99
LDFLAGS=-lSDL

EXECUTABLE=matrix_view

#compilers

CC=gcc
CXX=g++

ifeq ($(DEBUG), 1)
	CFLAGS+= -g
else
	CFLAGS+= -O2
endif

ifeq ($(CLANG), 1)
	CC=clang
	CXX=clang++
endif

ifeq ($(OPENCL), 1)
    SOURCES+= physics.cl
    CFLAGS+= -DOPENCL -I/usr/local/cuda/include
	LDFLAGS+= -lOpenCL
endif

all: $(EXECUTABLE)



cleanDebug: clean Debug

linecount:
	cat *.cpp *.c *.h | wc -l

clean:
	rm *.o
	rm $(EXECUTABLE)

Debug: all

Release: all

$(EXECUTABLE): $(OBJECTS)
	$(CC) $^ $(LDFLAGS) -o $@

main.o: main.c $(HEADERS)
	$(CC) $(CFLAGS) $< -o $@

matrix_file.o: matrix_file.c $(HEADERS)
	$(CC) $(CFLAGS) $< -o $@

renderer.o: renderer.c $(HEADERS)
	$(CC) $(CFLAGS) $< -o $@

sdl_view.o: sdl_view.c $(HEADERS)
	$(CC) $(CFLAGS) $< -o $@
