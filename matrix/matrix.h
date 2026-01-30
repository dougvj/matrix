#ifndef MATRIX_H
#define MATRIX_H

#ifdef OPENCL
#include <CL/cl.h>
#endif


#include "matrix_structs.h"
#include "physics.h"
#include "video.h"
#include "viewspace.h"
#include "thread.h"

namespace Matrix {

#ifndef OPENCL
#define GETMASS(ENT) ENT.m
#define GETVELX(ENT) ENT.vel.x
#define GETVELY(ENT) ENT.vel.y
#define GETVELZ(ENT) ENT.vel.z
#define GETACCX(ENT) ENT.acc.x
#define GETACCY(ENT) ENT.acc.y
#define GETACCZ(ENT) ENT.acc.z
#define GETPOSX(ENT) ENT.pos.x
#define GETPOSY(ENT) ENT.pos.y
#define GETPOSZ(ENT) ENT.pos.z
#else
#define GETMASS(ENT) ENT.pos->w
#define GETVELX(ENT) ENT.vel->x
#define GETVELY(ENT) ENT.vel->y
#define GETVELZ(ENT) ENT.vel->z
#define GETACCX(ENT) ENT.acc->x
#define GETACCY(ENT) ENT.acc->y
#define GETACCZ(ENT) ENT.acc->z
#define GETPOSX(ENT) ENT.pos->x
#define GETPOSY(ENT) ENT.pos->y
#define GETPOSZ(ENT) ENT.pos->z
#endif

struct Entity_Base {
    int r,b,g;
    float c;
    float rad;
#ifndef OPENCL
    float m;
    float3 pos;
    float3 vel;
    float3 acc;
#else

    cl_float4* pos;
    cl_float4* vel;
    cl_float4* acc;
#endif
};

//This class wraps the entity accessor functions, independent of CL or CPU
class Entity {
private:
    //This contains everything we want to know about entities
    Entity_Base e;
public:
#ifdef OPENCL
    //We *MUST* create it from an open CL data structure
    Entity(cl_float4* pos, cl_float4* vel, cl_float4* acc) {
        e.r = 255;
        e.g = 255;
        e.b = 255;
        e.c = 0;
        e.rad = 10;
        e.pos = pos;
        e.vel = vel;
        e.acc = acc;
    }
#else
    Entity() {
        e.r = 255;
        e.g = 255;
        e.b = 255;
        e.c = 0;
        e.rad = 10;
        e.m = 100;
        e.pos.x = 0;
        e.pos.y = 0;
        e.pos.z = 0;
        e.vel.x = 0;
        e.vel.y = 0;
        e.vel.z = 0;
        e.acc.x = 0;
        e.acc.y = 0;
        e.acc.z = 0;
    }
#endif
    //Mass
    inline void setMass(float mass) {
        GETMASS(e) = mass;
    }
    inline float getMass() {
        return GETMASS(e);
    }
    //Charge
    inline void setCharge(float charge) {
        e.c = charge;
    }
    inline float getCharge() {
        return e.c;
    }
    //Color
    inline void setColor(int r, int g, int b) {
        e.r = r;
        e.g = g;
        e.b = b;
    }
    inline int getColorR() {
        return e.r;
    }
    inline int getColorG() {
        return e.g;
    }
    inline int getColorB() {
        return e.b;
    }
    //Radius
    inline void setRadius(float radius) {
        e.rad = radius;
    }
    inline int getRadius() {
        return e.rad;
    }
    //Position
    inline void setPosition(float x, float y, float z) {
        GETPOSX(e) = x;
        GETPOSY(e) = y;
        GETPOSZ(e) = z;
    }
    inline void setPosition(float3 p) {
#ifndef OPENCL
        GETPOSX(e) = p.x;
        GETPOSY(e) = p.y;
        GETPOSZ(e) = p.z;
#else
        GETPOSX(e) = p.f->x;
        GETPOSY(e) = p.f->y;
        GETPOSZ(e) = p.f->z;
#endif
    }
    inline float3 getPosition() {
#ifdef OPENCL
        float3 t;
        t.f->x = GETPOSX(e);
        t.f->y = GETPOSY(e);
        t.f->z = GETPOSZ(e);
        return t;
#else
        return e.pos;
#endif
    }
    //Velocity
    inline void setVelocity(float x, float y, float z) {
        GETVELX(e) = x;
        GETVELY(e) = y;
        GETVELZ(e) = z;
    }
    inline void setVelocity(float3 v) {
        GETVELX(e) = GETF3(v, x);
        GETVELY(e) = GETF3(v, y);
        GETVELZ(e) = GETF3(v, z);
    }
    inline float3 getVelocity() {
#ifdef OPENCL
        float3 t;
        GETF3(t, x) = GETVELX(e);
        GETF3(t, y) = GETVELY(e);
        GETF3(t, z) = GETVELZ(e);
        return t;
#else
        return e.vel;
#endif
    }
    //Acceleration
    inline void setAcceleration(float3 a) {
        GETACCX(e) = GETF3(a, x);
        GETACCY(e) = GETF3(a, y);
        GETACCZ(e) = GETF3(a, z);
    }
    inline void setAcceleration(float x, float y, float z) {
        GETACCX(e) = x;
        GETACCY(e) = y;
        GETACCZ(e) = z;
    }
    inline float3 getAcceleration() {
#ifdef OPENCL
        float3 t;
        GETF3(t, x) = GETACCX(e);
        GETF3(t, y) = GETACCY(e);
        GETF3(t, z) = GETACCZ(e);
        return t;
#else
        return e.acc;
#endif
    }
};

class Engine: public Threading::Thread {
private:
#ifdef OPENCL
    //Initialization Variables
    cl_platform_id platform;
    cl_context context;
    cl_command_queue queue;
    cl_device_id device;
    cl_program program;
    cl_kernel krn;

    cl_mem pos_in;
    cl_mem vel_in;
    cl_mem acc_in;
    cl_mem pos_out;
    cl_mem vel_out;
    cl_mem acc_out;


    //Stuff for actual simulation
    cl_float4* pos;
    cl_float4* vel;
    cl_float4* acc;
    bool enabled;
    int count;
#endif
    std::vector<Entity*> EntityList;
    const static int LIST_SIZE = 200000;
public:
    Engine();
    ViewSpace* Renderer;
    void EntryPoint();
#ifndef OPENCL
    PhysicsEngine* Physics;
#endif
    void StartPhysics();
    void StopPhysics();
    float SquareRootFloat(float number);
    void AddEntity(Entity& toAdd, bool exclusive);
    void AddEntity(Entity* toAdd, bool exclusive);
    void RemoveEntity(int ID);
    void ResetMatrixVelocities();
    void JoltMatrix();
    void DumpMatrix();
    Entity* getNewEntity();
};
};

#endif
