#include "matrix.h"
#include "defines.h"
#include "physics.h"
#include <iostream>
#include <cmath>
#include <unistd.h>
#include <cassert>
#include <ctime>

using namespace std;
using namespace Matrix;


PhysicsWorker::PhysicsWorker(PhysicsEngine& Engine): m_Engine(Engine) {
    m_Processing = false;
    m_Start = 0;
    m_End = 0;
}

//This is the entry point to our physics worker thread
void PhysicsWorker::EntryPoint() {
    //TODO ICK! that is ugly
    while(1) {
        int gcount = 0;
        m_ProcessingMutex.Lock();
        if (!m_Processing) {
            m_ProcessingMutex.Unlock();
            m_ProcessData.Wait();
            m_ProcessingMutex.Lock();
        }
        m_ProcessingMutex.Unlock();
        //Process Points
        //Now we need to do our share of calculations
        for (int i = m_Start; i < m_End; i++) {
            //Now for each point we calculate the force vectors caused by gravity against every other point.
            for (int j = i; j < m_Engine.PointVector.size(); j++) {
                if (i == j) continue; //Gravity with oneself is dangerous
                if (PhysicsMath::Collision(m_Engine.PointVector[i]->getRadius(), m_Engine.PointVector[j]->getRadius(), m_Engine.PointVector[i]->getPosition(), m_Engine.PointVector[j]->getPosition())) {
                    if (EXCLUSION_ENABLED) {
                        float3 t1, t2;
                        PhysicsMath::enforceExclusion(&t1, &t2,
                                                      m_Engine.PointVector[i]->getMass(), m_Engine.PointVector[j]->getMass(),
                                                      m_Engine.PointVector[i]->getRadius(), m_Engine.PointVector[j]->getRadius(),
                                                      m_Engine.PointVector[i]->getPosition(), m_Engine.PointVector[j]->getPosition());
                        m_Engine.PointVector[i]->setPosition(t1);
                        m_Engine.PointVector[j]->setPosition(t2);
                    }


                    if (CFORCE_ENABLED) {
                        float3 t1, t2;
                        if (PhysicsMath::Converging(m_Engine.PointVector[i]->getPosition()-m_Engine.PointVector[j]->getPosition(), m_Engine.PointVector[i]->getVelocity()))
                            PhysicsMath::cForce(&t1, &t2, m_Engine.PointVector[i]->getMass(),
                                                m_Engine.PointVector[i]->getVelocity(),
                                                m_Engine.PointVector[j]->getMass(),
                                                m_Engine.PointVector[j]->getVelocity(),
                                                m_Engine.PointVector[i]->getPosition(),
                                                m_Engine.PointVector[j]->getPosition());
                        m_Engine.PointVector[i]->setVelocity(t1);
                        m_Engine.PointVector[j]->setVelocity(t2);
                    }
                    if (SINGULARITY_ENABLED)
                        continue;

                }
                float3 eforce, gforce;
                if (GFORCE_ENABLED)
                    gforce = PhysicsMath::gForce(
                                 m_Engine.PointVector[i]->getMass(), m_Engine.PointVector[j]->getMass(),
                                 m_Engine.PointVector[i]->getPosition(), m_Engine.PointVector[j]->getPosition());
                if (EFORCE_ENABLED)
                    eforce = PhysicsMath::eForce(m_Engine.PointVector[i]->getCharge(), m_Engine.PointVector[j]->getCharge(), m_Engine.PointVector[i]->getPosition(), m_Engine.PointVector[j]->getPosition());
                float3 tforce = gforce + eforce;
                gcount++;
                //Now we add the force vectors
                m_Engine.PointVectorForce[i] += tforce;
                m_Engine.PointVectorForce[j] += tforce * -1;
                if (ENABLE_RECLAMATION) {
                    float ve = PhysicsMath::escapeVelocity(m_Engine.getTotalMass(),
                                                           length(m_Engine.PointVector[i]->getPosition()));
                    if (length(m_Engine.PointVector[i]->getVelocity()) > ve) {
                        m_Engine.PointVector[i]->getVelocity() = normalize(m_Engine.PointVector[i]->getVelocity()) * ve / 2;
                    }
                }
            }
            if (GALAXY_ENABLED) {
                float3 bulge_force = PhysicsMath::gForce(m_Engine.PointVector[i]->getMass(), BULGE_MASS, m_Engine.PointVector[i]->getPosition(), float3());
                float3 halo_force = PhysicsMath::gForceDisk(m_Engine.PointVector[i]->getMass(), m_Engine.PointVector[i]->getPosition(), HALO_MASS, HALO_RADIUS, float3());
                m_Engine.PointVectorForce[i] += bulge_force + halo_force;
            }

        }
        for (int i = m_ExclusiveStart; i < m_ExclusiveEnd; i++) {
            //Now for each point we calculate the force vectors caused by gravity against every other point.
            for (int j = 0; j < m_Engine.PointVector.size(); j++) {
                if (PhysicsMath::Collision(m_Engine.ExclusivePointVector[i]->getRadius(), m_Engine.PointVector[j]->getRadius(), m_Engine.ExclusivePointVector[i]->getPosition(), m_Engine.PointVector[j]->getPosition())) {
                    /*PhysicsMath::enforceExclusion(&m_Engine.ExclusivePointVector[i]->getPosition(), &m_Engine.PointVector[j]->getPosition(),
                    							  m_Engine.ExclusivePointVector[i]->getMass(), m_Engine.PointVector[j]->getMass(),
                    				 	 	 	  m_Engine.ExclusivePointVector[i]->getRadius(), m_Engine.PointVector[j]->getRadius(),
                    				 	 	 	  m_Engine.ExclusivePointVector[i]->getPosition(), m_Engine.PointVector[j]->getPosition());*/



                    /*if (PhysicsMath::Converging(m_Engine.PointVector[i]->getPosition()-m_Engine.PointVector[j]->getPosition(), m_Engine.PointVector[i]->getVelocity()))
                    		PhysicsMath::cForce(&m_Engine.PointVector[i]->getVelocity(), &m_Engine.PointVector[j]->getVelocity(), m_Engine.PointVector[i]->getMass(),
                    	                					 m_Engine.PointVector[i]->getVelocity(),
                    	                					 m_Engine.PointVector[j]->getMass(),
                    	                					 m_Engine.PointVector[j]->getVelocity(),
                    	                					 m_Engine.PointVector[i]->getPosition(),
                    	                					 m_Engine.PointVector[j]->getPosition());
                    	*/
                    if (!SINGULARITY_ENABLED)
                        continue;

                }
                float3 gforce = PhysicsMath::gForce(
                                    m_Engine.ExclusivePointVector[i]->getMass(), m_Engine.PointVector[j]->getMass(),
                                    m_Engine.ExclusivePointVector[i]->getPosition(), m_Engine.PointVector[j]->getPosition());
                float3 eforce = PhysicsMath::eForce(m_Engine.ExclusivePointVector[i]->getCharge(), m_Engine.PointVector[j]->getCharge(), m_Engine.ExclusivePointVector[i]->getPosition(), m_Engine.PointVector[j]->getPosition());
                float3 cforce = gforce + eforce;
                gcount++;
                //Now we add the force vectors
                m_Engine.ExclusivePointVectorForce[i] += cforce;
                m_Engine.PointVectorForce[j] += cforce * -1;
                if (ENABLE_RECLAMATION) {
                    float ve = PhysicsMath::escapeVelocity(m_Engine.getTotalMass(),
                                                           length(m_Engine.ExclusivePointVector[i]->getPosition()));
                    if (length(m_Engine.ExclusivePointVector[i]->getVelocity()) > ve) {
                        m_Engine.ExclusivePointVector[i]->getVelocity() = normalize(m_Engine.ExclusivePointVector[i]->getVelocity()) * ve / 2;
                    }
                }
            }
            if (GALAXY_ENABLED) {
                float3 bulge_force = PhysicsMath::gForce(m_Engine.ExclusivePointVector[i]->getMass(), BULGE_MASS, m_Engine.ExclusivePointVector[i]->getPosition(), float3());
                float3 halo_force = PhysicsMath::gForceDisk(m_Engine.ExclusivePointVector[i]->getMass(), m_Engine.ExclusivePointVector[i]->getPosition(), HALO_MASS, HALO_RADIUS, float3());
                m_Engine.ExclusivePointVectorForce[i] += bulge_force + halo_force;
            }

        }
        m_ProcessingMutex.Lock();
        m_Processing = false;
        m_ProcessingMutex.Unlock();
        m_ProcessingFinished.Signal();
    }
}

void PhysicsWorker::ProcessPoints(int start, int end, int estart, int eend) {
    WaitProcessing();
    m_Start = start;
    m_End = end;
    m_ExclusiveStart = estart;
    m_ExclusiveEnd = eend;
    m_ProcessingMutex.Lock();
    m_Processing = true;
    m_ProcessingMutex.Unlock();
    m_ProcessData.Signal();
}

void PhysicsWorker::WaitProcessing() {
    m_ProcessingMutex.Lock();
    if (m_Processing) {
        m_ProcessingMutex.Unlock();
        m_ProcessingFinished.Wait();
        m_ProcessingMutex.Lock();
    }
    m_ProcessingMutex.Unlock();
}

void PhysicsWorker::WaitProcessingSpin() {
    while (m_Processing) {
        usleep(10);
    }
}

void PhysicsEngine::Profile() {

}

PhysicsEngine::PhysicsEngine(int NumWorkerThreads) {
    m_Delay = PHYSICS_DELAY;
    m_Step = PHYSICS_STEP;
    total_mass = 0;
    //Here we allocated the worker threads
    WorkerThreads = new PhysicsWorker*[NumWorkerThreads];
    for (int i = 0; i < NumWorkerThreads; i++) {
        WorkerThreads[i] = new PhysicsWorker(*this);
    }
    m_NumWorkerThreads = NumWorkerThreads;
    m_Processing = false;
}

void PhysicsEngine::EntryPoint() {
    StartEngine();
}



void PhysicsEngine::RegisterEntity(Entity* toAdd) {
    Engine.Lock();
    total_mass = toAdd->getMass();
    PointVector.push_back(toAdd);
    PointVectorForce.push_back(float3(0, 0, 0));
    //ResetForceMatrix();
    Engine.Unlock();
}

void PhysicsEngine::RegisterExclusiveEntity(Entity* toAdd) {
    Engine.Lock();
    total_mass = toAdd->getMass();
    ExclusivePointVector.push_back(toAdd);
    ExclusivePointVectorForce.push_back(float3(0, 0, 0));
    Engine.Unlock();
}

void PhysicsEngine::DeregisterEntity(Entity* toDeregister) {

}


bool PhysicsEngine::IsProcessing() {
    return m_Processing;
}

void PhysicsEngine::ResetForces() {
    for (int i = 0; i < PointVectorForce.size(); i++) {
        GETF3(PointVectorForce[i],x) = 0;
        GETF3(PointVectorForce[i],y) = 0;
        GETF3(PointVectorForce[i],z) = 0;
    }
    for (int i = 0; i < ExclusivePointVectorForce.size(); i++) {
        GETF3(ExclusivePointVectorForce[i],x) = 0;
        GETF3(ExclusivePointVectorForce[i],y) = 0;
        GETF3(ExclusivePointVectorForce[i],z) = 0;
    }
}

void PhysicsEngine::StartEngine() {
    gcount = 0;
    time_t offset = 0;
    time_t start = time(NULL);
    for (int i = 0; i < m_NumWorkerThreads; i++) {
        WorkerThreads[i]->Start();
    }
    std::cout<<"Physics subsystem initialized with "<<m_NumWorkerThreads<<" Worker Threads\n";

    //TODO while(1) looks ugly, I need to fix it
    while(1) {
        Engine.Lock();
        m_Processing = true;

        ResetForces();
        //Calculate Gravitational Force
        int division = PointVector.size() / (float)m_NumWorkerThreads;
        int division1 = ExclusivePointVector.size() / (float)m_NumWorkerThreads;
        for (int i =0; i < m_NumWorkerThreads - 1; i++) {
            WorkerThreads[i]->ProcessPoints(i * division, i * division + division, i * division1, i * division1 + division1);
        }
        WorkerThreads[m_NumWorkerThreads-1]->ProcessPoints((m_NumWorkerThreads-1) * division, PointVector.size(), (m_NumWorkerThreads-1) * division1, ExclusivePointVector.size());
        //cout<<"Initialized Worker Threads, now wating...\n";
        for (int i = 0; i < m_NumWorkerThreads; i++) {
            //To avoid deadlock, if we dont have that many points to process, just do a spin wait
            if (PointVector.size() < 20) WorkerThreads[i]->WaitProcessingSpin();
            else WorkerThreads[i]->WaitProcessing();
        }
        //Now update the physics
        for (int i = 0; i < PointVector.size(); i++) {
            float3 a, v, p;
            PhysicsMath::UpdatePhysics(PointVector[i]->getMass(), PointVector[i]->getAcceleration(), a, PointVector[i]->getVelocity(), v, PointVector[i]->getPosition(), p, m_Step, PointVectorForce[i]);
            PointVector[i]->setAcceleration(a);
            PointVector[i]->setVelocity(v);
            PointVector[i]->setPosition(p);
        }
        for (int i = 0; i < ExclusivePointVector.size(); i++) {
            float3 a, v, p;
            PhysicsMath::UpdatePhysics(ExclusivePointVector[i]->getMass(), ExclusivePointVector[i]->getAcceleration(), a, ExclusivePointVector[i]->getVelocity(), v, ExclusivePointVector[i]->getPosition(), p, m_Step, ExclusivePointVectorForce[i]);
            ExclusivePointVector[i]->setAcceleration(a);
            ExclusivePointVector[i]->setVelocity(v);
            ExclusivePointVector[i]->setPosition(p);
        }
        m_Processing = false;
        float t = (time(NULL) - start);
        if (t > 1)
            printf("%4.6f s\n", t);
        start = time(NULL);
        FrameComplete.Signal();
        Engine.Unlock();
        usleep(m_Delay);
    }
}
