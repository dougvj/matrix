#include "matrix.h"
#include <cmath>
#include <unistd.h>
#include <iostream>
#include "defines.h"
#include <fstream>
using namespace std;
using namespace Matrix;


//////////////////////////////////////////////////////
//
// Matrix Engine
//////////////////////////////////////////////////////


/*
================
SquareRootFloat
================
*/
float Engine::SquareRootFloat(float number) {
    long i;
    ufpu_t x, y;
    const float f = 1.5F;

    x = number * 0.5F;
    y  = number;
    i  = * ( long * ) &y;
    i  = 0x5f3759df - ( i >> 1 );
    y  = * ( float * ) &i;
    y  = y * ( f - ( x * y * y ) );
    y  = y * ( f - ( x * y * y ) );
    return number * y;
}


void Engine::AddEntity(Entity* toAdd, bool exclusivity) {
    //TODO Fix this registration thing with OPENCL
#ifndef OPENCL
    if (exclusivity)
        Physics->RegisterExclusiveEntity(toAdd);
    else
        Physics->RegisterEntity(toAdd);
#endif
    return EntityList.push_back(toAdd);
}

void Engine::RemoveEntity(int ID) {
    assert(0);
    //EntityList.Remove(ID);
}

void Engine::StartPhysics() {
#ifndef OPENCL
    Physics->Start();
#else
    enabled = true;
#endif
}

void Engine::StopPhysics() {
#ifndef OPENCL
    Physics->Kill();
#else
    enabled = false;
#endif
}

Engine::Engine() {
    Renderer = new ViewSpace(1024, 768, EntityList);
#ifdef OPENCL
    count = 0;
    enabled = false;

    //We will initialize the opencl stuff here
    cl_int error = 0;
    // Platform
    error = clGetPlatformIDs(1, &platform, NULL);
    assert(error == CL_SUCCESS);
    // Device
    error = clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 1, &device, NULL);
    assert(error == CL_SUCCESS);
    // Context
    context = clCreateContext(NULL, 1, &device, NULL, NULL, &error);
    assert(error == CL_SUCCESS);
    // Command-queue
    queue = clCreateCommandQueue(context, device, 0, &error);
    assert(error == CL_SUCCESS);
    int size = LIST_SIZE * sizeof(cl_float4);


    pos = (cl_float4*)malloc(LIST_SIZE * sizeof(cl_float4));
    vel = (cl_float4*)malloc(LIST_SIZE * sizeof(cl_float4));
    acc = (cl_float4*)malloc(LIST_SIZE * sizeof(cl_float4));

    pos_out = clCreateBuffer(context, CL_MEM_WRITE_ONLY, size, NULL, &error);
    vel_out = clCreateBuffer(context, CL_MEM_WRITE_ONLY, size, NULL, &error);
    acc_out = clCreateBuffer(context, CL_MEM_WRITE_ONLY, size, NULL, &error);
    const char* FILE_NAME = "physics.cl";

    FILE *fp;
    fp = fopen(FILE_NAME, "r");
    if (!fp) {
        fprintf(stderr, "Failed to load the kernel.\n");
        exit(1);
    }
    fseek(fp, 0, SEEK_END);
    int sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    char* buf = new char[sz + 1];
    buf[sz] = '\0';
    fread(buf, sizeof(char), sz, fp);
    fclose(fp);

    program = clCreateProgramWithSource(context, 1, (const char**)&buf, (const size_t*)&sz, &error);
    assert(error == CL_SUCCESS);
    error = clBuildProgram(program, 1, &device, NULL, NULL, NULL);
    if (error != CL_SUCCESS) {
        char log[1000];
        error = clGetProgramBuildInfo(program, device, CL_PROGRAM_BUILD_LOG, sizeof(char[1000]), &log , NULL);
        printf("Log%i:\n%s\n",error, log);
    }
    assert(error == CL_SUCCESS);

    krn = clCreateKernel(program, "physics_kern", &error);
    
    assert(error == CL_SUCCESS);

#else
    Physics = new PhysicsEngine(NUM_THREADS);
#endif
}

void Engine::EntryPoint() {
    Renderer->Start();
#ifdef OPENCL
    int frames = 0;
    cl_int error = 0;

    time_t old = time(NULL);
    int size = LIST_SIZE * sizeof(cl_float4);

    size_t local_ws = 256;
    size_t global_ws = NUM_PARTICLES;// / local_ws;
    pos_in = clCreateBuffer(context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, size, pos, &error);
    vel_in = clCreateBuffer(context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, size, vel, &error);
    acc_in = clCreateBuffer(context, CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, size, acc, &error);
	
    error  = clSetKernelArg(krn, 0, sizeof(cl_float), &PHYSICS_STEP);
	error |= clSetKernelArg(krn, 1, sizeof(cl_float), &BULGE_MASS);
	error |= clSetKernelArg(krn, 2, sizeof(cl_float), &HALO_MASS);
	error |= clSetKernelArg(krn, 3, sizeof(cl_float), &HALO_RADIUS);
    error |= clSetKernelArg(krn, 4, sizeof(cl_mem), &pos_in);
    error |= clSetKernelArg(krn, 5, sizeof(cl_mem), &pos_out);
    error |= clSetKernelArg(krn, 6, sizeof(cl_mem), &vel_in);
    error |= clSetKernelArg(krn, 7, sizeof(cl_mem), &vel_out);
    error |= clSetKernelArg(krn, 8, sizeof(cl_mem), &acc_in);
    error |= clSetKernelArg(krn, 9, sizeof(cl_mem), &acc_out);
    error |= clSetKernelArg(krn, 10, sizeof(cl_float4) * 256, NULL);
    assert(error == CL_SUCCESS);
    //DumpMatrix();
#endif
    while(1) {
#ifndef OPENCL
        Physics->WaitFrame();
        Renderer->UpdateFrame();
#else
        if (enabled) {
            frames++;


            error = clEnqueueWriteBuffer(queue, pos_in, CL_TRUE, 0, LIST_SIZE * sizeof(cl_float4), pos, 0, NULL, NULL);
            error |= clEnqueueWriteBuffer(queue, vel_in, CL_TRUE, 0, LIST_SIZE * sizeof(cl_float4), vel, 0, NULL, NULL);
            error |= clEnqueueWriteBuffer(queue, acc_in, CL_TRUE, 0, LIST_SIZE * sizeof(cl_float4), acc, 0, NULL, NULL);
            assert(error == CL_SUCCESS);

            cl_event wait;
            error = clEnqueueNDRangeKernel(queue, krn, 1, NULL, &global_ws, &local_ws, 0, NULL, &wait);
            assert(error == CL_SUCCESS);

            error = clWaitForEvents(1, &wait);
            assert(error == CL_SUCCESS);

            error = clEnqueueReadBuffer(queue, pos_out, CL_TRUE, 0, LIST_SIZE * sizeof(cl_float4), pos, 0, NULL, NULL);
            error |= clEnqueueReadBuffer(queue, vel_out, CL_TRUE, 0, LIST_SIZE * sizeof(cl_float4), vel, 0, NULL, NULL);
            error |= clEnqueueReadBuffer(queue, acc_out, CL_TRUE, 0, LIST_SIZE * sizeof(cl_float4), acc, 0, NULL, NULL);
            assert(error == CL_SUCCESS);
            /*if (time(NULL) - old > 1) {
                old = time(NULL);
                cout<<frames<<" FPS \n";
                frames = 0;
            }*/
            Renderer->UpdateFrame();
        }
        else {
            usleep(50000);
        }
#endif
    }
}

void Engine::JoltMatrix() {
    DumpMatrix();
    return;
    srand(time(NULL));
    for(int i = 0; i < EntityList.size(); i++) {
        float x = (rand() % JOLT_RANGE * 100) / 100.0f - JOLT_RANGE/2;
        float y = (rand() % JOLT_RANGE * 100) / 100.0f - JOLT_RANGE/2;
        float z = (rand() % JOLT_RANGE * 100) / 100.0f - JOLT_RANGE/2;
        cout<<"("<<x<<","<<y<<","<<z<<")\n";
        EntityList[i]->setVelocity(x, y, z);
    }
}

void Engine::DumpMatrix() {
    for (int i = 0; i < EntityList.size(); i++) {
        cout<<GETF3(EntityList[i]->getPosition(), x)<<" ";
        cout<<GETF3(EntityList[i]->getPosition(), y)<<" ";
        cout<<GETF3(EntityList[i]->getPosition(), z)<<"\n";
    }
}

void Engine::ResetMatrixVelocities() {
    for (int i = 0; i < EntityList.size(); i++)
        EntityList[i]->setVelocity(0, 0, 0);
}

Entity* Engine::getNewEntity() {

#ifndef OPENCL
    return new Entity;
#else
    count++;
    int c = count;
    return new Entity(&pos[c], &vel[c], &acc[c]);
#endif

}
