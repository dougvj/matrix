#ifndef VIEWSPACE_H
#define VIEWSPACE_H
#include "thread.h"
#include "video.h"
#include "matrix_structs.h"
#include "matrix_fwd.h"
#include "defines.h"
#include <vector>

namespace Matrix {
class ViewSpace: public Threading::Thread {
private:
    Threading::Condition Data;
    int frame_num;
    Video::SDLScreen* MainScreen;
    int ScreenX;
    int ScreenY;
    int** DensityMatrix;
    float3 CameraPosition;
    float3 CameraAngle;
    ufpu_t ViewPort;
    ufpu_t RadialDistance(ufpu_t a, ufpu_t b);
    std::vector<Entity*>& EntityList;
    ScreenPosition_t RenderPoint(float3 Position);
    void CheckKeyboard();
public:
    ViewSpace(int x, int y, std::vector<Entity*>& List);
    void Update();
    void setPosition(float3 Position) {
        CameraPosition = Position;
    }
    void setAngle(float3 Angle) {
        CameraAngle = Angle;
    }
    void setVeiwPort(ufpu_t Veiw) {
        ViewPort = Veiw;
    }
    void UpdateFrame();
    void MovePos(int direction);
    void MoveAnglePhi(int direction);
    void MoveAngleTheta(int direction);
    void EntryPoint();
};
}

#endif
