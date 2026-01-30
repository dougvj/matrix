#include "video.h"
#include <SDL/SDL_gfxPrimitives.h>
#include <iostream>
using namespace std;

int Video::SDLScreen::initVideo() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout<<"Unable to init support libraries.\n";
        return -1;
    }
    else return 0;
}

int Video::SDLScreen::setMode(int x, int y, int c) {
    this->x = x;
    this->y = y;
    surface = SDL_SetVideoMode(x, y, c, SDL_HWSURFACE|SDL_ANYFORMAT);
    if (surface == NULL) {
        cout<<"Unable to set "<<x<<" x "<<y<<" x "<<y<<" Video Mode. "<<SDL_GetError()<<"\n";
        return -1;
    }
    else {
        cout<<"Set at "<<x<<"x"<<y<<"x"<<surface->format->BitsPerPixel<<"\n";
        return 0;
    }
}

void Video::SDLSurface::Lock() {
    if (SDL_MUSTLOCK(surface)) {
        if (SDL_LockSurface(surface) < 0) {
            cout<<"Unable to lock surface: "<<SDL_GetError()<<" \n";
            return;
        }
    }
}

void Video::SDLSurface::Unlock() {
    if (SDL_MUSTLOCK(surface)) SDL_UnlockSurface(surface);
}

void Video::SDLScreen::blitSurface(Surface& surfaceToBlit, int x, int y) {
    blitSurface(dynamic_cast<SDLSurface&>(surfaceToBlit), x, y);
}

void Video::SDLScreen::blitSurface(SDLSurface& surfaceToBlit, int x, int y) {
    SDL_Surface* blitsurface = surfaceToBlit.getSDLSurface();
    if (surface->format->palette && blitsurface->format->palette) {
        SDL_SetColors(surface, blitsurface->format->palette->colors, 0,
                      blitsurface->format->palette->ncolors);
    }
    SDL_Rect rect;
    rect.x = x;
    rect.y = y;
    rect.w = blitsurface->w;
    rect.h = blitsurface->h;
    if(SDL_BlitSurface(blitsurface, NULL, surface, &rect) < 0) {
        cout<<"BlitSurface error: "<<SDL_GetError()<<"\n";

    }
}

SDL_Surface* Video::SDLSurface::getSDLSurface() {
    return surface;
}


void Video::SDLSurface::setPixel(int x, int y, uint32_t pixel) {
    int bpp = surface->format->BytesPerPixel;
    /* Here p is the address to the pixel we want to set */
    Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;

    switch(bpp) {
    case 1:
        *p = pixel;
        break;

    case 2:
        *(Uint16 *)p = pixel;
        break;

    case 3:
        if(SDL_BYTEORDER == SDL_BIG_ENDIAN) {
            p[0] = (pixel >> 16) & 0xff;
            p[1] = (pixel >> 8) & 0xff;
            p[2] = pixel & 0xff;
        } else {
            p[0] = pixel & 0xff;
            p[1] = (pixel >> 8) & 0xff;
            p[2] = (pixel >> 16) & 0xff;
        }
        break;

    case 4:
        *(Uint32 *)p = pixel;
        break;
    }
}

uint32_t Video::SDLSurface::getPixel(int x, int y) {
    int bpp = surface->format->BytesPerPixel;
    /* Here p is the address to the pixel we want to retrieve */
    Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;

    switch(bpp) {
    case 1:
        return *p;

    case 2:
        return *(Uint16 *)p;

    case 3:
        if(SDL_BYTEORDER == SDL_BIG_ENDIAN)
            return p[0] << 16 | p[1] << 8 | p[2];
        else
            return p[0] | p[1] << 8 | p[2] << 16;

    case 4:
        return *(Uint32 *)p;

    default:
        return 0;       /* shouldn't happen, but avoids warnings */
    }
}

void Video::SDLScreen::setp(int r, int g, int b, int x, int y) {
    Uint32 color;
    color = SDL_MapRGB(surface->format, r, g, b);
    this->Lock();
    this->setPixel(x, y, color);
    if (SDL_MUSTLOCK(surface)) {
        SDL_UnlockSurface(surface);
    }
    SDL_UpdateRect(surface, x, y, 1, 1);
}

void Video::SDLSurface::setPixel(int r, int g, int b, int x, int y) {
    Uint32 color;
    color = SDL_MapRGB(surface->format, r, g, b);
    setPixel(x, y, color);
}

void Video::SDLScreen::Update() {
    SDL_UpdateRect(surface, 0, 0, this->x, this->y);

}

void Video::SDLScreen::Update(int x, int y, int xsize, int ysize) {
    SDL_UpdateRect(surface, x, y, 1, 1);
}

int Video::Image::loadImage(const char* filename) {
    if (strstr(filename, "png") != NULL || strstr(filename, "PNG")) {
        return loadPNG(filename);
    }
    else if (strstr(filename, "bmp") != NULL || strstr(filename, "BMP")) {
        return loadBMP(filename);
    }
    else {
        cout<<"loadImage: Unable to determine filetype for image "<<filename<<"\n";
        return -2;
    }
}

int Video::SDLImage::loadPNG(const char* filename) {
    /* Load the PNG file into a surface */
    if (surface != NULL) {
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load(filename);
    if (surface == NULL) {
        cout<<"Couldn't load "<<filename<<": "<< IMG_GetError();
        return -1;
    }
    return 0;
}

int Video::SDLImage::loadBMP(const char* filename) {
    /* Load the BMP file into a surface */
    if (surface != NULL) {
        SDL_FreeSurface(surface);
    }
    surface = SDL_LoadBMP(filename);
    if (surface == NULL) {
        cout<<"Couldn't load "<<filename<<": "<< IMG_GetError();
        return -1;
    }
    return 0;
}

Video::Image::Image() {

}

Video::Image::~Image() {

}

Video::Surface::Surface() {

}

Video::Surface::~Surface() {

}

Video::SDLSurface::SDLSurface() {

}

Video::SDLSurface::~SDLSurface() {

}

Video::SDLImage::SDLImage() {

}

Video::SDLImage::~SDLImage() {

}

Video::Screen::Screen() {

}

Video::Screen::~Screen() {

}

Video::SDLScreen::SDLScreen() {
    cout<<"The video system has been initialized.\n";
    surface = NULL;
}

Video::SDLScreen::~SDLScreen() {

}

void Video::SDLScreen::saveScreenshot(int num) {
    char filename[32];
    sprintf(filename, "frames/%u.bmp", num);
    SDL_SaveBMP(surface, filename);
}

int Video::SDLSurface::drawCircle(int r, int g, int b, int x, int y, int rad) {
    Uint32 color;
    color =  0xDD;//SDL_MapRGB(surface->format, 100, 100, 100);
    color += b << 8;
    color += g << 16;
    color += r << 24;
    return filledCircleColor(surface, x, y, rad, color);
}

int Video::SDLSurface::drawLine(int r, int g, int b, int x, int y, int x2, int y2) {
    Uint32 color;
    color = 0xFF;
    color += b << 8;
    color += g << 16;
    color += r << 24;
    return aalineColor(surface, x, y, x2, y2, color);
}

int Video::SDLSurface::fillRect(int r, int g, int b, int a, int x, int y, int w, int h) {
    Uint32 color;
    color = SDL_MapRGBA(surface->format, r, g, b, a);
    SDL_Rect rect;
    rect.x = x;
    rect.y = y;
    rect.w = w;
    rect.h = h;
    //boxRGBA(surface, x, y, w, h, r, g, b, 0);
    return SDL_FillRect(surface, &rect, color);
}

int Video::SDLSurface::fillRect(int r, int g, int b, int a) {
    Uint32 color;
    color = SDL_MapRGBA(surface->format, r, g, b, a);
    return SDL_FillRect(surface, NULL, color);
}

int Video::SDLSurface::fillRect(int r, int g, int b, int x, int y, int w, int h) {
    Uint32 color;
    color = SDL_MapRGB(surface->format, r, g, b);
    SDL_Rect rect;
    rect.x = x;
    rect.y = y;
    rect.w = w;
    rect.h = h;
    return SDL_FillRect(surface, &rect, color);
}

int Video::SDLSurface::fillRect(int r, int g, int b) {
    Uint32 color;
    color = SDL_MapRGB(surface->format, r, g, b);
    return SDL_FillRect(surface, NULL, color);
}

void Video::SDLSurface::initSurface(int x, int y, int c) {
    surface = SDL_CreateRGBSurface(SDL_HWSURFACE, x, y, c, 0, 0, 0, 0);
}
