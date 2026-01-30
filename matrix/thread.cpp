/**
 * \file thread.cpp
 * This file contains the implementation of the classes described in thread.h
 *
 * \author Doug Johnson
 */
#include "thread.h"
#include <iostream>

void Threading::Thread::Start() {
    pthread_create(&PosixThread, NULL, (void*(*)(void*))&StartThread, (void*)this);
}

void Threading::StartThread(Thread* Main) {
    Main->EntryPoint();
    pthread_exit(NULL);
}

void Threading::Thread::Join() {
    pthread_join(PosixThread, NULL);
}

Threading::Thread::~Thread() {
    Kill();
}

void Threading::Thread::Kill() {
    pthread_kill(PosixThread, SIGTERM);
}

Threading::Mutex::Mutex() {
    pthread_mutex_init(&PosixMutex, NULL);
}

void Threading::Mutex::Lock() {
    pthread_mutex_lock(&PosixMutex);
}

void Threading::Mutex::Unlock() {
    pthread_mutex_unlock(&PosixMutex);
}

Threading::Mutex::~Mutex() {
    pthread_mutex_destroy(&PosixMutex);
}


Threading::Condition::Condition() {
    pthread_mutex_init(&PosixMutex, NULL);
    pthread_cond_init(&PosixCondition, NULL);
}

void Threading::Condition::Wait() {
    pthread_mutex_lock(&PosixMutex);
    pthread_cond_wait(&PosixCondition, &PosixMutex);
    pthread_mutex_unlock(&PosixMutex);
}

void Threading::Condition::Signal() {
    pthread_mutex_lock(&PosixMutex);
    pthread_cond_signal(&PosixCondition);
    pthread_mutex_unlock(&PosixMutex);
}

Threading::Condition::~Condition() {
    pthread_mutex_destroy(&PosixMutex);
    pthread_cond_destroy(&PosixCondition);
}
