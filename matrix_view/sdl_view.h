#ifndef SDL_VIEW_H
#define SDL_VIEW_H

struct float3_t {
    float x, y, z;
};

typedef struct float3_t float3;

struct s_pos_t {
    int x, y;
    float d;
};

typedef struct s_pos_t s_pos;

void setCameraAngle(float3 angle);
void setCameraPosition(float3 position);

void initVideo(int x, int y);

void interfaceLoop(); 
void renderFrame(float3* frame_array, int size);


#endif
