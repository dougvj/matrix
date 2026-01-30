#include "sdl_view.h"
#include <math.h>
#include <unistd.h>
#include <SDL/SDL.h>

static SDL_Surface* screen;
static int frame_num;
static int sx; //Screen X
static int sy; //Screen Y
static int ** dm; //Density Matrix
static float3 c_pos; //Camera Position
static float3 c_angle; //Camera Angle
static float vp; //ViewPort

#define max(a,b) \
     (a > b ? a : b)

#define min(a,b) \
     (a < b ? a : b)


#define pi 3.14159265
#define RECT_DIST_SCALE 40000
#define DENSITY_MAGNITUDE 40
#define DUMP_FRAMES 0

void setCameraAngle(float3 angle) {
    c_angle = angle;
}

void setCameraPosition(float3 pos) {
    c_pos = pos;
}

float computeRadialDistance(float a, float b) {
    float dist = a - b;
    if (abs(dist) > pi) {
        if (dist > 0) return -((2 * pi) - dist);
        else return  ((2 * pi) + dist);
    }
    return dist;
}

float length(float3 t) {
    return sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
}

s_pos projectPoint(float3* in) {
    s_pos out;
    float3* T = &c_angle;
    float3* A = in;
    float3* C = &c_pos;

    float3 E;
    E.x = 0;
    E.y = 0;
    E.z = 1000;
    float3 D;

    D.x = cos(T->y) * 
                (sin(T->z) * 
                (A->y - C->y) + 
                cos(T->z) * 
                (A->x - C->x)) - 
                sin(T->y) * 
                (A->z - 
                C->z);

    D.y = sin(T->x) * 
                (cos(T->y) * 
                (A->z - 
                C->z) + 
                sin(T->y) * 
                (sin(T->z) * 
                (A->y - 
                C->y) + 
                cos(T->z) * 
                (A->x - C->x))) + 
                cos(T->x) * 
                (cos(T->z) * 
                (A->y - C->y) - 
                sin(T->z) * (A->x - 
                C->x));

    D.z = cos(T->x) * 
                (cos(T->y) * 
                (A->z - C->z) + sin(T->y) * 
                (sin(T->z) * (A->y - 
                C->y) + 
                cos(T->z) * (A->x - 
                C->x))) - 
                sin(T->x) * (cos(T->z) * (A->y - 
                C->y) - 
                sin(T->z) * 
                (A->x - C->x));

    //cout<<A.x<<" "<<A.y<<" "<<A.z<<" \n";

    out.x = (sx / 2) + (D.x - E.x) * (E.z / D.z);
    out.y = (sy / 2) + (D.y - E.y) * (E.z / D.z);
    float3 dist;
    dist.x = in->x - c_pos.x;
    dist.y = in->y - c_pos.y;
    dist.z = in->z - c_pos.z;
    out.d = length(dist);
    return out;
}

static inline int lock_screen() {
    if (SDL_MUSTLOCK(screen))                                                  
        return SDL_LockSurface(screen); 
    return 0;
}

static inline int clear_screen() {
    Uint32 color;                                                                
    color = SDL_MapRGB(screen->format, 0, 0, 0);                                
    return SDL_FillRect(screen, NULL, color); 
}

static int set_pixel(int r, int g, int b, int x, int y) {
    Uint32 color;                                                                
    color = SDL_MapRGB(screen->format, r, g, b);                                
    SDL_Rect rect;                                                               
    rect.x = x;                                                                  
    rect.y = y;                                                                  
    rect.w = 1;                                                                  
    rect.h = 1;                                                                  
    return SDL_FillRect(screen, &rect, color); 
}

static void update_screen() {
    SDL_UpdateRect(screen, 0, 0, sx, sy);
}

static void unlock_screen() {
    if (SDL_MUSTLOCK(screen))
        SDL_UnlockSurface(screen);
}

void generateColor(int intensity, int *r, int *g, int *b) {
    const int max = 50;
    int step = max / 5;
    int offset = intensity % step;
    float percent = offset / (float)step;
    float apercent = 1 - percent;
    int scale = intensity / step;
    const int MAX = 255;
    printf("intensity: %u scale: %u, percent: %f, apercent: %f, step: %u, offset: %u\n", intensity, scale, percent, apercent, step, offset);
    switch(scale) {
        case 0:
            *r = 0;
            *g = percent * MAX;
            *b = apercent * MAX;
        break;
        case 1:
            *r = percent * MAX;;
            *g = MAX;
            *b = 0;
        break;
        case 2:
            *r = MAX;
            *g = apercent* MAX;
            *b = percent * MAX;
        break;
        case 3:
            *r = MAX;
            *g = 0;
            *b = apercent * MAX;
        break;
        case 4:
            *r = MAX;
            *g = percent * MAX;
            *b = percent * MAX;
        break;
        default:
            *r = *g = *b = MAX;
    }
    printf("r: %u g: %u b: %u\n", *r, *g, *b);
}

void renderFrame(float3* frame_array, int size) {
        static int color_cache_r[10000];
        static int color_cache_g[10000];
        static int color_cache_b[10000];
        static int first = 1;
        if (first) {
            for (int i = 0; i < 10000; i++)  { 
                color_cache_r[i] = -1;
                color_cache_g[i] = -1;
                color_cache_b[i] = -1;
            }
            first = 0;
        }
        lock_screen();
        clear_screen();
        for (int e = 0; e < size; e++) {
            float3* c = &frame_array[e];
            s_pos pos = projectPoint(c);
            if (pos.x >= sx ) continue;
            if (pos.x < 0) continue;
            if (pos.y >= sy ) continue;
            if (pos.y < 0) continue;
            int rad = max(1, (pow(pos.d, -1) * RECT_DIST_SCALE * (300) / 29.0f));
            if (rad != 1) {
                for (int i = pos.x - rad / 2; i < pos.x + rad / 2; i++) {
                    for (int j = pos.y - rad / 2; j < pos.y + rad / 2 ; j++) {
                        if (i < 0 || j < 0) 
                            continue;
                        if (i >= sx || j >= sy) 
                            continue;
                        dm[i][j]++;
                    }
                }
            }
            else {
                dm[pos.x][pos.y]++;
            }
        }
        for (int i = 0; i < sx; i++) {
            for (int j = 0; j < sy; j++) {
                int density = dm[i][j];
                //TODO add a color scale for the visualization
                if (color_cache_r[density] == -1 && density != 0) {
                    generateColor(density, &color_cache_r[density], 
                                           &color_cache_g[density],
                                           &color_cache_b[density]);
                }
                dm[i][j] = 0;
                int r = color_cache_r[density];
                int g = color_cache_g[density];
                int b = color_cache_b[density];
                if (r != -1 && b != -1 && g != -1)
                   set_pixel(r, g, b, i, j);
            }
        }
        float3 null;
        null.x = null.y = null.z = 0;
        float3 posx;
        posx.x = 100000; posx.y = posx.z = 0;
        float3 posy;
        posy.y = 100000; posy.x = posy.z = 0;
        float3 posz;
        posz.z = 100000; posz.x = posz.y = 0;
        s_pos sNull = projectPoint(&null);
        s_pos sPosx = projectPoint(&posx);
        s_pos sPosy = projectPoint(&posy);
        s_pos sPosz = projectPoint(&posz);
//        drawLine(255,0,0,sPosx.x, sPosx.y, sNull.x, sNull.y);
//        drawLine(0,255,0,sPosy.x, sPosy.y, sNull.x, sNull.y);
//        drawLine(0,0,255,sPosz.x, sPosz.y, sNull.x, sNull.y);
        update_screen();
        if (DUMP_FRAMES) {
            char filename[32];
            sprintf(filename, "frames/%u.bmp", frame_num);
            SDL_SaveBMP(screen, filename);

            printf("Frame %u\b", frame_num);
            frame_num++;
        }
        unlock_screen();
}


static int center = 0;
static int pos = 0;
static int radius = 0;
static int radial_pos = 0;
static int fly_speed = 100;
static float r_s = -50000;
static float p_s = 0;

void interfaceLoop() {
    SDL_Event keyevent;    //The SDL event that we will poll to get events.

    SDL_PollEvent(&keyevent);   //Poll our SDL key event for any keystrokes.

    switch(keyevent.type) {
    case SDL_KEYDOWN:
        switch(keyevent.key.keysym.sym) {
        case SDLK_PAGEUP:
            center = -1;
            break;
        case SDLK_PAGEDOWN:
            center = 1;
            break;
        case SDLK_LEFT:
            radial_pos = 1;
            break;
        case SDLK_RIGHT:
            radial_pos = -1;
            break;
        case SDLK_UP:
            radius = 1;
            break;
        case SDLK_DOWN:
            radius = -1;
            break;
        case SDLK_LCTRL:
            pos = -1;
            break;
        case SDLK_SPACE:
            pos = 1;
            break;
        case SDLK_EQUALS:
            fly_speed *= 2;
            break;
        case SDLK_MINUS:
            fly_speed /= 2;
            fly_speed = max(1, fly_speed);
            break;
        case SDLK_RIGHTBRACKET:
            break;
        case SDLK_LEFTBRACKET:
            break;
        default:
            break;
        }
        break;
    case SDL_KEYUP:
        switch(keyevent.key.keysym.sym) {
        case SDLK_PAGEUP:
            center = 0;
            break;
        case SDLK_PAGEDOWN:
            center = 0;
            break;
        case SDLK_LEFT:
            radial_pos = 0;
            break;
        case SDLK_RIGHT:
            radial_pos = 0;
            break;
        case SDLK_UP:
            radius = 0;
            //cout<<"Up\n";
            break;
        case SDLK_DOWN:
            radius = 0;
            break;
        case SDLK_SPACE:
            pos = 0;
            break;
        case SDLK_LCTRL:
            pos = 0;
            break;
        default:
            break;
        }
        break;
    case SDL_QUIT:
        exit(0);
        break;
    }

    p_s += radial_pos / (100 / 3.0f);//(float)radial_pos /((1000.0) *  fly_speed);
    r_s += fly_speed * radius;
    c_pos.y += fly_speed * pos;
    c_pos.x = sin(p_s) * r_s;
    c_pos.z = cos(p_s) * r_s;
    c_angle.y= p_s;
    c_angle.z= 0;//atan(GETF3(Position, y)/ Position.z);
    if (c_pos.z == 0) {
        c_angle.x= 0;
        c_angle.y= 0;
    }
    c_angle.z= center * .01;

}

int initView(int x, int y)  {
    //Create density matrix
    dm = malloc(sizeof(int*) * x);
    for (int i = 0; i < x; i++) {
        dm[i] = malloc(sizeof(int) * y);
        for (int j = 0; j < y; j++)
            dm[i][j] = 0;
    }
    frame_num = 0;
    vp = pi / 4;
    c_angle.x = 0;
    c_angle.y = 0;
    c_angle.z = 0;
    c_pos.x = 0;
    c_pos.y = 0;
    c_pos.z = 0;
    sx = x;
    sy = y;
    SDL_Init(SDL_INIT_VIDEO);
    screen = SDL_SetVideoMode(x, y, 24, SDL_HWSURFACE|SDL_ANYFORMAT);
    if (screen == NULL) {
        printf("Error setting video mode: %s\n", SDL_GetError());
        return -1;
    }
    return 1;
}
