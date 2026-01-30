HEADERS=defines.h matrix.h matrix_fwd.h matrix_structs.h physics.h physics_fwd.h thread.h video.h viewspace.h
SOURCES=main.cpp matrix.cpp physics.cpp thread.cpp viewspace.cpp video.cpp
OBJECTS=main.o matrix.o physics.o thread.o viewspace.o video.o

CUDA_HEADERS=physics_cuda.cuh cutil_math.h
CUDA_SOURCES=physics_cuda.cu
CUDA_OBJECTS=physics_cuda.o

OPENCL=1
CLANG=1
DEBUG=0

CFLAGS=-c 
LDFLAGS=-lpthread -lSDL -lSDL_gfx  -lSDL_image

EXECUTABLE=matrix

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
	$(CXX) $^ $(LDFLAGS) -o $@

main.o: main.cpp $(HEADERS)
	$(CXX) $(CFLAGS) $< -o $@

matrix.o: matrix.cpp $(HEADERS)
	$(CXX) $(CFLAGS) $< -o $@

physics.o: physics.cpp $(HEADERS)
	$(CXX) $(CFLAGS) $< -o $@

thread.o: thread.cpp thread.h
	$(CXX) $(CFLAGS) $< -o $@

viewspace.o: viewspace.cpp $(HEADERS)
	$(CXX) $(CFLAGS) $< -o $@

video.o: video.cpp video.h
	$(CXX) $(CFLAGS) $< -o $@

physics_cuda.o: physics_cuda.cu physics_cuda.cuh
	$(CXX) $(CFLAGS) $< -o $@
