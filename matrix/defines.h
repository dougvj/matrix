#ifndef MAT__DEFINES_H
#define MAT__DEFINES_H
#include "matrix_structs.h"
#define FAST
#define FLOAT

#define FLAT_RAND

const int NUM_THREADS = 100;
//const int NUM_PARTICLES =  81920;
const int NUM_PARTICLES = 114688;
//const int NUM_PARTICLES = 16384;

//const int NUM_PARTICLES = 32768;
const ufpu_t PARTICLE_MASS = 4e16;
const ufpu_t PARTICLE_RADIUS = 5000;
const ufpu_t PARTICLE_CHARGE = 0;
const bool SPECIAL_PARTICLE_ONE_ENABLED = false;
const bool SPECIAL_PARTICLE_TWO_ENABLED = false;
const bool PARTICLE_EXCLUSIVITY = false;
const uint32_t PARTICLE_SPREAD = 2200000;
const uint32_t PARTICLE_CENTER_BUFFER = 0;
const ufpu_t SPECIAL_PARTICLE_MASS = 1e18;
const ufpu_t SPECIAL_PARTICLE_DISTANCE = 40000;
const ufpu_t SPECIAL_PARTICLE_VELOCITY = 0;
const ufpu_t CAMERA_ZOOM = -3e6;
const ufpu_t PHYSICS_STEP = .25f;
const ufpu_t PHYSICS_DELAY = 0;
const ufpu_t RECT_DIST_SCALE = 30000;
const ufpu_t SPECIAL_PARTICLE_RADIUS = 10000;
const ufpu_t SPECIAL_PARTICLE_CHARGE = 100000000;
const int JOLT_RANGE = 100;
const bool RENDER_SPHERE = true;
const bool DENSITY_RENDER = true;
const int DENSITY_MAGNITUDE = 50;
const bool CFORCE_ENABLED = false;
const bool EFORCE_ENABLED = false;
const bool GFORCE_ENABLED = true;
const bool EXCLUSION_ENABLED = false;
const bool SINGULARITY_ENABLED = false;
const bool ENABLE_RECLAMATION = false;
const bool DUMP_FRAMES = false;
const bool GALAXY_ENABLED = true;
const float BULGE_COEF = 1;
const float HALO_COEF = 5;
const float HALO_RAD_COEF = 3;
const float BULGE_MASS = BULGE_COEF * NUM_PARTICLES * PARTICLE_MASS;
const float HALO_MASS = HALO_COEF * NUM_PARTICLES * PARTICLE_MASS;
const float HALO_RADIUS = HALO_RAD_COEF * (PARTICLE_SPREAD / 2);


#endif
