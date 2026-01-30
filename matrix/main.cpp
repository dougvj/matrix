#ifdef OPENCL
#include <CL/cl.h>
#endif

#include "video.h"
#include "matrix.h"
#include <cmath>
#include <unistd.h>
#include "defines.h"

//We are going to be inside the matrix :)
using namespace Matrix;
using namespace std;


int center = 0;
int pos = 0;
int radius = 0;
int radial_pos = 0;
int fly_speed = 10000;
int physics_speed = PHYSICS_STEP;

void CheckKeyboard(Matrix::Engine &MatrixEngine) {

    SDL_Event keyevent;    //The SDL event that we will poll to get events.

    SDL_PollEvent(&keyevent);   //Poll our SDL key event for any keystrokes.

    switch(keyevent.type) {
    case SDL_KEYDOWN:
        switch(keyevent.key.keysym.sym) {
        case SDLK_PAGEUP:
            center = -1;
            break;
        case SDLK_PAGEDOWN:
            center = 1;
            break;
        case SDLK_LEFT:
            radial_pos = 1;
            break;
        case SDLK_RIGHT:
            radial_pos = -1;
            break;
        case SDLK_UP:
            radius = 1;
            //cout<<"Down\n";
            break;
        case SDLK_DOWN:
            radius = -1;
            break;
        case SDLK_LCTRL:
            pos = -1;
            break;
        case SDLK_SPACE:
            pos = 1;
            break;
        case SDLK_EQUALS:
            fly_speed *= 2;
            cout<<"FLYSPEED: "<<fly_speed<<"\n";
            break;
        case SDLK_MINUS:
            fly_speed /= 2;
            fly_speed = max(1, fly_speed);
            cout<<"FLYSPEED: "<<fly_speed<<"\n";
            break;
        case SDLK_RIGHTBRACKET:
            physics_speed *= 2;
            cout<<"SPEED: "<<physics_speed<<"\n";
            break;
        case SDLK_LEFTBRACKET:
            physics_speed /= 2;
            physics_speed = max(1, physics_speed);
            cout<<"SPEED: "<<physics_speed<<"\n";
            break;
        case SDLK_r:
            MatrixEngine.ResetMatrixVelocities();
            break;
        case SDLK_j:
            MatrixEngine.JoltMatrix();
            break;
        case SDLK_s:
            MatrixEngine.DumpMatrix();
            break;
        default:
            break;
        }
        break;
    case SDL_KEYUP:
        switch(keyevent.key.keysym.sym) {
        case SDLK_PAGEUP:
            center = 0;
            break;
        case SDLK_PAGEDOWN:
            center = 0;
            break;
        case SDLK_LEFT:
            radial_pos = 0;
            break;
        case SDLK_RIGHT:
            radial_pos = 0;
            break;
        case SDLK_UP:
            radius = 0;
            //cout<<"Up\n";
            break;
        case SDLK_DOWN:
            radius = 0;
            break;
        case SDLK_SPACE:
            pos = 0;
            break;
        case SDLK_LCTRL:
            pos = 0;
            break;
        default:
            break;
        }
        break;
    case SDL_QUIT:
        exit(0);
        break;
    }
}

float calcEllipse(float t, float p, float a, float b) {
    return (a * b)/sqrt(pow(b * cos(t + p), 2) + pow(a * sin(t + p), 2));
}

//Our main function is simply a high level overview and abstraction of the rest of the program
int main (int argc, char** argv) {
    //Now we need to start the engine!
    Engine MatrixEngine;
    //Seed the random number genrator
    srand(time(NULL));
    //We need to create many more entities for use in our matrix
    for (int i = 0; i < NUM_PARTICLES; i++) {
        //We create a new entity here
        Entity* Dot = MatrixEngine.getNewEntity();
        //Now we set the properties of this entity
        Dot->setMass(PARTICLE_MASS);
        Dot->setCharge(PARTICLE_CHARGE);
        Dot->setColor(0, rand() % 256, rand() % 256);
        Dot->setRadius(PARTICLE_RADIUS);
        float3 p;
        float3 n;
        float r;
        float x;
        float y;
		float z;
		float t;
        int c = 0;
        #ifdef FLAT_RAND
		do {
            x = (rand() % PARTICLE_SPREAD) - (PARTICLE_SPREAD / 2.0f);
            y = (rand() % PARTICLE_SPREAD) - (PARTICLE_SPREAD / 2.0f);
			z = (rand() % PARTICLE_SPREAD) / 20 - (PARTICLE_SPREAD / 2.0f) / 20;
            r = sqrt(x * x + y * y + z * z);
        } while (r > (PARTICLE_SPREAD / 2.0f));
		#else
			r = (rand() % PARTICLE_SPREAD / 2.0f);
			t = rand() / 200.0f;
			x = sin(t) * r;
			y = cos(t) * r;
			z = (rand() % PARTICLE_SPREAD) / 20 - (PARTICLE_SPREAD / 2.0f) / 20;
		
		#endif
		GETF3(p,x) = x;
        GETF3(p,y) = y;
        GETF3(p,z) = z;
        Dot->setPosition(p);
        n = normalize(n);
        GETF3(n,x) = -GETF3(p,y);
        GETF3(n,y) = GETF3(p,x);
        GETF3(n,z) = -GETF3(p,z);
        float vo = 0;
        if (GALAXY_ENABLED) {
            float hf = PhysicsMath::gForceDisk(PARTICLE_MASS, HALO_MASS, r, HALO_RADIUS);
            float bf = PhysicsMath::gForce(PARTICLE_MASS, BULGE_MASS, r);
            float sf = PhysicsMath::gForceDisk(PARTICLE_MASS, PARTICLE_MASS * NUM_PARTICLES, r, PARTICLE_SPREAD / 2);
            vo = PhysicsMath::orbitalVelocity(hf, PARTICLE_MASS, r) + PhysicsMath::orbitalVelocity(bf, PARTICLE_MASS, r) + PhysicsMath::orbitalVelocity(sf, PARTICLE_MASS, r);
        }
        n = normalize(n);
        Dot->setVelocity(n * vo);
        MatrixEngine.AddEntity(Dot, PARTICLE_EXCLUSIVITY);

    }

    //These two entities are our special particles
    //Now we set the properties of our special particles
    if (SPECIAL_PARTICLE_TWO_ENABLED) {
        Entity* Test2 = MatrixEngine.getNewEntity();
        Test2->setCharge(SPECIAL_PARTICLE_CHARGE);
        Test2->setRadius(SPECIAL_PARTICLE_RADIUS);
        Test2->setMass(SPECIAL_PARTICLE_MASS);
        Test2->setColor(255, 255, 255);
        Test2->setPosition(0, SPECIAL_PARTICLE_DISTANCE, 0);
        Test2->setVelocity(-SPECIAL_PARTICLE_VELOCITY, 0, 0);
        MatrixEngine.AddEntity(Test2, false);
    }
    if (SPECIAL_PARTICLE_ONE_ENABLED) {
        Entity* Test = MatrixEngine.getNewEntity();
        Test->setCharge(SPECIAL_PARTICLE_CHARGE);
        Test->setRadius(SPECIAL_PARTICLE_RADIUS);
        Test->setMass(SPECIAL_PARTICLE_MASS);
        Test->setColor(255, 255, 0);
        Test->setPosition(0, -SPECIAL_PARTICLE_DISTANCE, 0);
        Test->setVelocity(SPECIAL_PARTICLE_VELOCITY, 0, 0);
        MatrixEngine.AddEntity(Test, false);
    }
    //Now we start the physics engine here
    MatrixEngine.StartPhysics();
    MatrixEngine.Start();
    //Now we do something special here that i am trying to figure out
    float3 Position;
    float3 Angle;
    float r = CAMERA_ZOOM;
    float p = 0;
    while(1) {
        CheckKeyboard(MatrixEngine);
        //float3 PosV = normalize(Angle) * theta * fly_speed;
        p += radial_pos / (100 / 3.0f);//(float)radial_pos /((1000.0) *  fly_speed);
        r += fly_speed * radius;
        GETF3(Position, y)+= fly_speed * pos;
        GETF3(Position, x)= sin(p) * r;
        GETF3(Position, z)= cos(p) * r;
        GETF3(Angle, y)= p;
        GETF3(Angle, x)= 0;//atan(GETF3(Position, y)/ Position.z);
        if (GETF3(Position, z)== 0) {
            GETF3(Angle, x)= 0;
            GETF3(Angle, y)= 0;
        }
        GETF3(Angle, z)+= center * .01;
        MatrixEngine.Renderer->setPosition(Position);
#ifndef OPENCL
        MatrixEngine.Physics->SetStep(physics_speed / 1000.0f);
#endif
        float rads;

        MatrixEngine.Renderer->setAngle(Angle);
        usleep(20000);
    }
}
