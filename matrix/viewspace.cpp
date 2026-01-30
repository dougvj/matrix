#include "matrix.h"
#include "viewspace.h"
#include <cmath>
#include <unistd.h>
using namespace Matrix;

ufpu_t ViewSpace::RadialDistance(ufpu_t a, ufpu_t b) {
    ufpu_t dist = a - b;
    if (abs(dist) > pi) {
        if (dist > 0) return -((2 * pi) - dist);
        else return  ((2 * pi) + dist);
    }
    return dist;
}

ScreenPosition_t ViewSpace::RenderPoint(float3 Position) {
    ScreenPosition_t Pos;
    float3 &T = CameraAngle;
    float3 &A = Position;
    float3 &C = CameraPosition;

    float3 E;
    GETF3(E,x) = 0;
    GETF3(E,y) = 0;
    GETF3(E,z) = 1000;
    float3 D;
    GETF3(D,x) = cos(GETF3(T,y)) * (sin(GETF3(T,z)) * (GETF3(A,y) - GETF3(C,y)) + cos(GETF3(T,z)) * (GETF3(A,x) - GETF3(C,x))) - sin(GETF3(T,y)) * (GETF3(A,z) - GETF3(C,z));
    GETF3(D,y) = sin(GETF3(T,x)) * (cos(GETF3(T,y)) * (GETF3(A,z) - GETF3(C,z)) + sin(GETF3(T,y)) * (sin(GETF3(T,z)) * (GETF3(A,y) - GETF3(C,y)) + cos(GETF3(T,z)) * (GETF3(A,x) - GETF3(C,x)))) + cos(GETF3(T,x)) * (cos(GETF3(T,z)) * (GETF3(A,y) - GETF3(C,y)) - sin(GETF3(T,z)) * (GETF3(A,x) - GETF3(C,x)));
    GETF3(D,z) = cos(GETF3(T,x)) * (cos(GETF3(T,y)) * (GETF3(A,z) - GETF3(C,z)) + sin(GETF3(T,y)) * (sin(GETF3(T,z)) * (GETF3(A,y) - GETF3(C,y)) + cos(GETF3(T,z)) * (GETF3(A,x) - GETF3(C,x)))) - sin(GETF3(T,x)) * (cos(GETF3(T,z)) * (GETF3(A,y) - GETF3(C,y)) - sin(GETF3(T,z)) * (GETF3(A,x) - GETF3(C,x)));
    //cout<<A.x<<" "<<A.y<<" "<<A.z<<" \n";

    Pos.x = (ScreenX / 2) + (GETF3(D,x) - GETF3(E,x)) * (GETF3(E,z) / GETF3(D,z));
    Pos.y = (ScreenY / 2) + (GETF3(D,y) - GETF3(E,y)) * (GETF3(E,z) / GETF3(D,z));
    float3 Distance;
    Distance = Position - CameraPosition;
    Pos.Depth = length(Distance);
    return Pos;
}

void ViewSpace::MovePos(int direction) {
    std::cout<<"Testing Move\n";
}

void ViewSpace::MoveAnglePhi(int direction) {
    std::cout<<"Testing Move Over\n";
}

void ViewSpace::MoveAngleTheta(int direction) {
    GETF3(CameraPosition,z) += direction * 100;
    std::cout<<"MOVE: ("<<GETF3(CameraPosition,x)<<","<<GETF3(CameraPosition,y)<<","<<GETF3(CameraPosition,z)<<")\n";
}

void ViewSpace::CheckKeyboard() {

}

void ViewSpace::UpdateFrame() {
    Data.Signal();
}

void ViewSpace::EntryPoint() {
    while(1) {
        MainScreen->Lock();
        MainScreen->fillRect(0, 0, 0);
        CheckKeyboard();
        for (int i = 0; i < EntityList.size(); i++) {
            Entity* Current = EntityList[i];
            ScreenPosition_t Pos = RenderPoint(Current->getPosition());

            //cout<<Current<<"\n";
            //cout<<Pos.x<<" ";
            //cout<<Pos.y<<"\n";
            if (Pos.x >= ScreenX ) continue;
            if (Pos.x < 0) continue;
            if (Pos.y >= ScreenY ) continue;
            if (Pos.y < 0) continue;
            int r =  Current->getColorR();
            int g =  Current->getColorG();
            int b =  Current->getColorB();

            int Radius = std::max(0.0, pow(Pos.Depth, -1) * RECT_DIST_SCALE * (Current->getRadius()) / 29.0f);
            if (DENSITY_RENDER) {
                for (int i = Pos.x - Radius / 2; i < std::min(Pos.x + Radius / 2 + 1, ScreenX - 1); i++) {
                    for (int j = Pos.y - Radius / 2; j < std::min(Pos.y + Radius / 2 + 1, ScreenY - 1); j++) {
                        if (i < 0 || j < 0) continue;
                        if (i >= ScreenX || j >= ScreenY) continue;
                        DensityMatrix[i][j]++;
                    }
                }
            }
            else {
                if (RENDER_SPHERE)
                    MainScreen->drawCircle(r, g, b, Pos.x, Pos.y, Radius);
                else
                    MainScreen->fillRect(r, g, b, Pos.x, Pos.y, Radius + 1, Radius + 1);
            }
            float3 v3 = Current->getPosition() + Current->getVelocity() * 1000;
            ScreenPosition_t v2 = RenderPoint(v3);
            //MainScreen->drawLine(255, 0, 255, v2.x, v2.y, Pos.x, Pos.y);
            //MainScreen->setPixel(r, g, b, Pos.x, Pos.y);
        };
        if (DENSITY_RENDER) {
            for (int i = 0; i < ScreenX; i++) {
                for (int j = 0; j < ScreenY; j++) {
                    int color = std::min(255, DensityMatrix[i][j] * DENSITY_MAGNITUDE);
                    DensityMatrix[i][j] = 0;
                    int r = color;
                    int g = color;
                    int b = color;
                    if (color != 0)
                        MainScreen->fillRect(r, g, b, i, j, 1, 1);
                }
            }
        }
        float3 null;
        float3 posx;
        GETF3(posx,x) = 100000;
        float3 posy;
        GETF3(posy,y) = 100000;
        float3 posz;
        GETF3(posz,z) = 100000;
        ScreenPosition_t sNull = RenderPoint(null);
        ScreenPosition_t sPosx = RenderPoint(posx);
        ScreenPosition_t sPosy = RenderPoint(posy);
        ScreenPosition_t sPosz = RenderPoint(posz);
        MainScreen->drawLine(255,0,0,sPosx.x, sPosx.y, sNull.x, sNull.y);
        MainScreen->drawLine(0,255,0,sPosy.x, sPosy.y, sNull.x, sNull.y);
        MainScreen->drawLine(0,0,255,sPosz.x, sPosz.y, sNull.x, sNull.y);
        MainScreen->Update();
        if (DUMP_FRAMES) {
            MainScreen->saveScreenshot(frame_num);
            std::cout<<"Frame "<<frame_num<<"\n";
            frame_num++;
        }
        MainScreen->Unlock();
        if (NUM_PARTICLES > 32768)
            Data.Wait();
        else
            usleep(10000);
    }
}

ViewSpace::ViewSpace(int x, int y, std::vector<Entity*>& List): EntityList(List) {
    DensityMatrix = new int*[x];
    for (int i = 0; i < x; i++) {
        DensityMatrix[i] = new int[y];
    }
    frame_num = 0;
    MainScreen = new Video::SDLScreen;
    ViewPort = pi / 4;
    GETF3(CameraAngle,x) = 0;
    GETF3(CameraAngle,y) = 0;
    GETF3(CameraAngle,z) = 0;
    GETF3(CameraPosition,x) = 0;
    GETF3(CameraPosition,y) = 0;
    GETF3(CameraPosition,z) = 0;
    ScreenX = x;
    ScreenY = y;
    MainScreen->setMode(x, y, 32);
    MainScreen->initVideo();
}

