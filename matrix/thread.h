/**
 * \file thread.h
 * Contains the definition of the thread class.
 *
 * \date Jul 18, 2008
 * \author Doug Johnson
 */

#ifndef THREAD_H_
#define THREAD_H_
#include <pthread.h>
#include <signal.h>

/** Contains every class that wraps parts of the posix threads library
  */
namespace Threading {

inline int GetThreadID() {
    return pthread_self();
}

/// The thread class wraps the p_threads library.
/// The thread class wraps the posix threads library into a nice encapsulated class. Classes must inherit from this to become thier own thread.
/// \date Jul 18 2008
/// \author Doug Johnson
class Thread {
private:
    pthread_t PosixThread; ///< The posix thread object

public:

    virtual void EntryPoint() = 0; ///< This is called by the StartThread function to begin a new thread. This function is declared as pure virtual because the Thread class will have nothing to execute until a class overrides this function.
    void Join(); ///< Blocks the calling thread until this thread terminates.
    virtual ~Thread();
    void Kill(); ///< Sends a kill signal to the thread and cleans up.
    void Start(); ///<This is called from a calling thread and spawns a new thread which begins at EntryPoint()
};

/// The StartThread function is used by the Thread class to initiate a thread.
/// The posix thread library can only start a thread with a non class member function since classes require extra paramaters that cannot be easily provided using p_thread. This function basically bootstraps the Thread class that it was called from and effectively makes that class a new thread.
/// \author Doug Johnson
/// \param Main the class that the new thread will call to start;
void StartThread(Thread* Main);

/// The Mutex class implements the mutex section of the p_threads library.
/// \date Jul 18 2008
/// \author Doug Johnson
class Mutex {
private:
    pthread_mutex_t PosixMutex; ///< The posix mutex object
public:
    Mutex(); ///< The constructor initializes the mutex object
    void Lock(); ///< This is to be called by a calling thread that indicates it wants to use the mutexed object.
    void Unlock(); ///< This function has to be called by the calling thread to indicate that it is done using the object
    ~Mutex(); ///< The deconstructor simply cleans everything up.
};
/// The Condition class implements the condition mechnism provided by the p_threads library.
/// \date Jul 18 2008
/// \author Doug Johnson
class Condition {
private:
    pthread_mutex_t PosixMutex; ///< This is the mutex needed to implement the condition
    pthread_cond_t PosixCondition; ///< This is the Posix condition object need as well
public:
    Condition(); ///< The Constructor initializes all nessesary objects used by the class
    void Wait(); ///< This routine blocks the calling thread until another thread calls the Signal() function
    void Signal(); ///< This routine unblocks all threads that are currently blocked by calling the Wait() function;
    ~Condition(); ///< The deconstuctor simply cleans everything up.
};
};
#endif
