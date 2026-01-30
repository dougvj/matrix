#ifndef PHYSICS_H
#define PHYSICS_H
#include "matrix_fwd.h"
#include "matrix_structs.h"
#include "thread.h"
#include "physics_fwd.h"
#include <cassert>
#include <vector>

namespace Matrix {

const float G = 6.673e-11f;
const float E = 2.71828183;

class Profiler {
private:
public:
};

//This class simply contains some functions that we use for calculations
class PhysicsMath {
public:
    /** Gravity
      *
      */

    static inline float gForce(float m1, float m2, float r) {
        return (m1 * m2 * G) / (r * r);
    }

    //This function calculates the gforce between two masses.
    //force1 and force2 are additive inverses of each other and represent the
    //output of the function. m1 and m2 are the masses of the two objects and
    //pos1 and pos2 their position. cr represents a kill radius wherein the
    //effect of gravity is nullified.
    static inline float3 gForce(float m1, float m2, float3 pos1, float3 pos2) {
        float3 d1 = pos1 - pos2;
        float3 d2 = pos2 - pos1;
        float d = dot(d1, d1);
        float force = (m1 * m2 * G) / d;
        return normalize(d2) * force;
    }

    static inline float gForceDisk(float m, float hm, float r, float hr) {
        if (r > hr)
            return gForce(m, hm, r);
        else
            return hm * r / (pi * hr * hr);
    }

    static inline float3 gForceDisk(float m, float3 pos, float hm, float hr, float3 hpos) {
        float3 d = hpos - pos;
        float r = length(d);
        if (r > hr) {
            return gForce(m, hm, pos, hpos);
        } else {
            float f = hm * r / (pi * hr * hr);
            return normalize(d) * f;
        }
    }

    static inline float orbitalVelocity(float m, float r) {
        return sqrt((G * m) / r);
    }

    static inline float orbitalVelocity(float f, float m, float r) {
        return sqrt((f * r) / m);
    }

    static inline float visVivaOrbit(float m, float r, float a) {
        return sqrt((G * m) * (2/r-1/a));
    }

    static inline float escapeVelocity(float m, float r) {
        return sqrt((2 * G * m) / r);
    }

    static inline float computeDensity(float a, float A, float r) {
        return a * pow(E, -A * pow(r, a));
    }
    /** Electromagnetism
      *
      */
    //This function calculates the electromagnetic force between two charged particles
    //force1 and force2 are additive inverses of each other and represent the output
    //of the function. c1 and c2 are the charge on object 1 and 2 respectively.
    //pos1 and pos2 are also respectively the objects position. cr represents a kill radius
    //where the attractive effect is neutralized if the two objects are withing that
    //distance.
    static inline float3 eForce(float c1, float c2, float3 pos1, float3 pos2) {
        const float Ke = 8.988e9;
        float3 d1 = pos1 - pos2;
        float3 d2 = pos2 - pos1;
        float d = dot(d1, d1);
        float force = (c1 * c2 * Ke) / d;
        return normalize(d2) * -force;
    }

    /**
     * Collision Detection
     */
    //This function determines whether two particles have collided
    static inline bool Collision(float r1, float r2, float3 pos1, float3 pos2) {
        float3 d1 = pos1-pos2;
        float3 d2 = pos2-pos1;
        float d = std::abs(dot(d1, d2));
        //std::cout<<d<<" "<<((r1 + r2) * (r1 + r2))<<"\n";
        if (d < ((r1 + r2) * (r1 + r2))) {
            return true;
        }
        return false;
    }

    static inline float3 projectToPlane(float3 n, float3 v) {
        //float3 p;
        n = normalize(n);
        /*float a = v.x;
        float b = v.y;
        float c = v.z;
        float x = n.x;
        float y = n.y;
        float z = n.z;*/
        return v - (n * dot(v, n));
        //p.x = ((a * z * z) + (c * x * z) + (a * y * y) + (b * x * y));
        //p.y = ((b * z * z) - (c * y * z) + (z * x * y) + (b * x * x));
        //p.z = -(((b*y-a*x) * z)-(c * y * y) - (c * x * x));
        //	return p;
    }

    /** Elastic Collision Force (assuming due to strong force, pauli's exlusion etc
      *
      */
    //This function calculates the collision velocity between two particles using
    //the laws of momentum and energy.
    static inline void cForce(float3* nv1, float3* nv2, float m1, float3 v1, float m2, float3 v2, float3 pos1, float3 pos2) {

        float3 n = pos1 - pos2;
        float3 t1;
        float3 t2;
        //Now we compute the projection onto the tangent plane
        t1 = projectToPlane(n, v1);
        t2 = projectToPlane(n, v2);
        float3 v1n = v1 - t1;
        float3 v2n = v2 - t2;
        float3 v1nf = (v1n*(m1 - m2) + v2n * 2 * m2) / (m1 + m2);
        float3 v2nf = (v2n*(m1 - m2) + v1n * 2 * m1) / (m1 + m2);
        //std::cin.get();
        *nv1 = v1nf + t1;
        *nv2 = v2nf + t2;

        /*
         * Debugging
         */
        /*std::cout<<"POS1:";
        pos1.print();
        std::cout<<"POS2:";
        pos2.print();
        std::cout<<"N:\n";
        n.print();
        std::cout<<"V1:\n";
        v1.print();
        std::cout<<"V2:\n";
        v2.print();
        std::cout<<"NV1:\n";
        nv1->print();
        std::cout<<"NV2:\n";
        nv2->print();
        std::cout<<"T1:\n";
        t1.print();
        std::cout<<"T2:\n";
        t2.print();
        std::cin.get();*/
    }

    /**
     * Returns true if the two vectors are converging, false if diverging
     */

    static inline bool Converging(float3 a, float3 b) {
        a = a * -1;
        /*	std::cout<<"A: ";
        	a.print();
        	std::cout<<"\nB: ";
        	b.print();
        	std::cout<<"\n";
        	std::cin.get(); */
        return (length(a  + b) > length(a - b));
    }

    /** Energy Equations
      *
      */
    //Rest Mass Energy
    static inline float restEnergy(float m) {
        const float C = 2.9998e8;
        return m * C * C;
    }

    //Kinetic Energy (componentized)
    static inline float3 kineticEnergy(float3 v, float m) {
        return v * v * (.5 * m);
    }

    //Pauli's Exclusion Princple (Sorta)
    static inline void enforceExclusion(float3* npos1, float3* npos2, float m1, float m2, float r1, float r2, float3 pos1, float3 pos2) {
        float d = length(pos1 - pos2);
        float3 n = normalize(pos1 - pos2);
        float e = std::abs(r1 + r2 - d);
        *npos1 = pos1 + ((n * e) * (m1 + m2) / m1);
        *npos2 = pos2 + (((n * e) * (m1 + m2) / m2) * -1);

    }

    //This function updates the physics elements due to force, etc
    static inline void UpdatePhysics(float m, float3 old_a, float3& a, float3 old_v, float3& v, float3 old_p, float3& p, float dt, float3 f) {
        a = f / m;
        v = old_v + (a + old_a) * .5f * dt;
        p = old_p + v * dt + a * dt * dt * .5f;
    }
};

//This class defines a worker thread for the system
class PhysicsWorker: public Threading::Thread {
private:
    int m_Start, m_End;
    int m_ExclusiveStart, m_ExclusiveEnd;
    PhysicsEngine& m_Engine;
    Threading::Condition m_ProcessData;
    Threading::Mutex m_ProcessingMutex;
    bool m_Processing;
    Threading::Condition m_ProcessingFinished;
public:
    PhysicsWorker(PhysicsEngine& Engine);
    void EntryPoint();
    void ProcessPoints(int start, int end, int estart, int eend);
    void WaitProcessing();
    void WaitProcessingSpin();
};

class PhysicsEngine: public Threading::Thread {
private:
    friend class PhysicsWorker;
    //This variable indicates whether or not we are processing data at the moment
    bool m_Processing;
    //Here we have our array of worker threads that is allocated by the constructor
    PhysicsWorker** WorkerThreads;
    //This tells us how many worker threads we are gonna allocated for the process
    int m_NumWorkerThreads;
    //This variable indicated how long (in milliseconds) that we want to delay our processing
    ufpu_t m_Delay;
    //This indicates hte resolution of the physics
    ufpu_t m_Step;

    Threading::Condition FrameComplete;
    float total_mass;
    //This mutex locks access to the engine when it is in the middle of a processing routine
    Threading::Mutex Engine;
    //This is a counter of the number of physics operations for statistical purposes
    int gcount;
    //Mutex that keeps the threads from killing each other
    Threading::Mutex gcount_mutex;
    //This is a pointer to the global point matrix list as registered to us
    std::vector<float3> PointVectorForce;
    std::vector<float3> ExclusivePointVectorForce;
    std::vector<Entity*> PointVector;
    std::vector<Entity*> ExclusivePointVector;
    void StartEngine();
    void Profile();
    void ResetForces();
public:
    float GetStep() {
        return m_Step;
    }
    void SetStep(float Step) {
        m_Step = Step;
    }
    float getTotalMass() {
        return total_mass;
    }
    void WaitFrame() {
        FrameComplete.Wait();
    }
    bool IsProcessing();
    PhysicsEngine(int NumWorkerThreads);
    void RegisterEntity(Entity* toRegister);
    void RegisterExclusiveEntity(Entity* toRegister);
    void DeregisterEntity(Entity* toDeRegister);
    void EntryPoint();
};

}

#endif
