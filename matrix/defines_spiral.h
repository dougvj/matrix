#ifndef DEFINES_H
#define DEFINES_H
#include "matrix_structs.h"
#define FAST
#define FLOAT

const int NUM_THREADS = 10;
const int NUM_PARTICLES = 150000;
const ufpu_t PARTICLE_MASS = 1;
const ufpu_t PARTICLE_RADIUS = 1000;
const ufpu_t PARTICLE_CHARGE = 0;
const bool ENABLE_ORBITAL_VELOCITY = true;
const bool SPECIAL_PARTICLE_ONE_ENABLED = true;
const bool SPECIAL_PARTICLE_TWO_ENABLED = true;
const bool PARTICLE_EXCLUSIVITY = true;
const uint32_t PARTICLE_SPREAD = 500000;
const uint32_t PARTICLE_CENTER_BUFFER = 10000;
const ufpu_t SPECIAL_PARTICLE_MASS = 10e18;
const ufpu_t SPECIAL_PARTICLE_DISTANCE = 30000;
const ufpu_t SPECIAL_PARTICLE_VELOCITY = 10;
const ufpu_t CAMERA_ZOOM = -3e5;
const ufpu_t PHYSICS_STEP = 1000;
const ufpu_t PHYSICS_DELAY = 0;
const ufpu_t RECT_DIST_SCALE = 30000;
const ufpu_t SPECIAL_PARTICLE_RADIUS = 10000;
const ufpu_t SPECIAL_PARTICLE_CHARGE = -10;
const int JOLT_RANGE = 1000;
const bool RENDER_SPHERE = true;
const bool DENSITY_RENDER = false;
const int DENSITY_MAGNITUDE = 10;
const bool DISK_COMPRESSION = true;
const bool CIRCULAR = true;
const bool INCLINED = false;
const bool CFORCE_ENABLED = true;
const bool EFORCE_ENABLED = false;
const bool GFORCE_ENABLED = true;
const bool EXCLUSION_ENABLED = true;
const bool SINGULARITY_ENABLED = false;
const bool GENERATE_SPIRAL = false;
const bool GENERATE_DENSITY_WAVE = false;
const int RING_NUM = 10;
const int ABBERATION_SIZE = 20;
#endif
