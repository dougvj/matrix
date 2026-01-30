#include "renderer.h"
#include "sdl_view.h"


void mxRenderFrame(struct mx_entity* list, int size) {
    static int init = 0;
    if (init == 0) {
        initView(1024, 768);
        float3 cam_pos;
        cam_pos.x = 0;
        cam_pos.y = 0;
        cam_pos.z = -30000;
        setCameraPosition(cam_pos);
        cam_pos.z = 1;
        setCameraAngle(cam_pos);
        init = 1;
    }
    renderFrame((float3*) list, size);    
}

void mxRenderLoop() {
    interfaceLoop();    
}
