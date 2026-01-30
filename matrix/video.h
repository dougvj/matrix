#ifndef VIDEO_H
#define VIDEO_H

#include <SDL/SDL.h>
#include <SDL/SDL_image.h>

namespace Video {
void shouldQuit();

class Surface {
private:
protected:
public:
    Surface();
    ~Surface();
    virtual void initSurface(int x, int y, int c) = 0;
    virtual void setPixel(int r, int g, int b, int x, int y) = 0;
    virtual void setPixel(int x, int y, uint32_t pixel) = 0;
    virtual int fillRect(int r, int g, int b, int a, int x, int y, int w, int h) = 0;
    virtual int fillRect(int r, int g, int b, int x, int y, int w, int h) = 0;
    virtual int fillRect(int r, int g, int b, int a) = 0;
    virtual int fillRect(int r, int g, int b) = 0;
    virtual int drawCircle(int r, int g, int b, int x, int y, int rad) = 0;
    virtual int drawLine(int r, int g, int b, int x, int y, int x2, int y2) = 0;
    virtual uint32_t getPixel(int x, int y) = 0;
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
};

class SDLSurface: public Surface {
private:
protected:
    SDL_Surface* surface;
public:
    SDLSurface();
    ~SDLSurface();
    virtual void initSurface(int x, int y, int c);
    virtual void setPixel(int r, int g, int b, int x, int y);
    virtual void setPixel(int x, int y, uint32_t pixel);
    virtual int fillRect(int r, int g, int b, int a, int x, int y, int w, int h);
    virtual int fillRect(int r, int g, int b, int x, int y, int w, int h);
    virtual int fillRect(int r, int g, int b, int a);
    virtual int fillRect(int r, int g, int b);
    virtual int drawCircle(int r, int g, int b, int x, int y, int rad);
    virtual int drawLine(int r, int g, int b, int x, int y, int x2, int y2);
    virtual uint32_t getPixel(int x, int y);
    virtual void Lock();
    virtual void Unlock();
    SDL_Surface* getSDLSurface();
};

class Image {
private:
protected:
    virtual int loadBMP(const char* filename) = 0;
    virtual int loadPNG(const char* filename) = 0;
public:
    Image();
    ~Image();
    int loadImage(const char* filename);
};

class SDLImage: public Image, public SDLSurface {
private:
    virtual int loadPNG(const char* filename);
    virtual int loadBMP(const char* filename);
public:
    SDLImage();
    ~SDLImage();
};

class Screen {
private:
protected:
    int x;
    int y;
public:
    Screen();
    ~Screen();
    virtual int setMode(int x, int y, int c) = 0;
    virtual void setp(int r, int g, int b, int x, int y) = 0;
    virtual void blitSurface(Surface& surfaceToBlit, int x, int y) = 0;
    virtual void saveScreenshot(int num) = 0;
    virtual void Update() = 0;
    virtual void Update(int x, int y, int xsize, int ysize) = 0;
};

class SDLScreen: public Screen, public SDLSurface {
private:
public:
    SDLScreen();
    ~SDLScreen();
    virtual int initVideo();
    virtual void setp(int r, int g, int b, int x, int y);
    virtual int setMode(int x, int y, int c);
    virtual void saveScreenshot(int num);
    virtual void blitSurface(Surface& surfaceToBlit, int x, int y);
    virtual void blitSurface(SDLSurface& surfaceToBlit, int x, int y);
    virtual void Update();
    virtual void Update(int x, int y, int xsize, int ysize);
};

}

#endif
