#ifndef MATRIX_STRUCTS_H
#define MATRIX_STRUCTS_H
#include <cmath>
#include <iostream>

#ifndef FLOAT
typedef float ufpu_t;
#elif DOUBLE
typedef double ufpu_t;
#elif LONG_DOUBLE
typedef long double ufpu_t;
#else
typedef float ufpu_t;
#endif

namespace Matrix {
const float pi = 3.141592653897f;

#ifdef OPENCL
#define GETF3(F, X) F.f->X
#else
#define GETF3(F, X) F.X
#endif

#ifndef OPENCL
struct float3 {
    float x;
    float y;
    float z;
    float3 operator+(float3 v) {
        float3 r;
        r.x = this->x + v.x;
        r.y = this->y + v.y;
        r.z = this->z + v.z;
        return r;
    }
    float3 operator+=(float3 v) {
        *this = v + *this;
        return *this;
    }
    float3 operator-=(float3 v) {
        *this = *this - v;
        return *this;
    }
    float3 operator-(float3 v) {
        float3 r;
        r.x = this->x - v.x;
        r.y = this->y - v.y;
        r.z = this->z - v.z;
        return r;
    }
    float3 operator*(float3 b) {
        float3 r;
        float3& a = *this;
        r.x = a.x * b.x;
        r.y = a.y * b.y;
        r.z = a.z * b.z;
        return r;
    }
    float3 operator*(ufpu_t n) {
        float3 r;
        r.x = x * n;
        r.y = y * n;
        r.z = z *n;
        return r;
    }
    float3 operator/(ufpu_t n) {
        float3 r;
        r.x = x / n;
        r.y = y / n;
        r.z = z / n;
        return r;
    }
    float3 operator/(float3 v) {
        float3 r;
        r.x = x / v.x;
        r.y = y / v.y;
        r.z = z / v.z;
        return v;
    }
    float3(float x = 0, float y = 0, float z = 0) {
        this->x = x;
        this->y = y;
        this->z = z;
    }
    float3(const float f) {
        this->x = f;
        this->y = f;
        this->z = f;
    }
    float3& operator=(float f) {
        this->x = f;
        this->y = f;
        this->z = f;
        return *this;
    }
    inline void print() {
        std::cout<<"["<<x<<","<<y<<","<<z<<"]\n";
    }
};

inline void PrintVector(float3 toPrint) {
    std::cout<<"("<<toPrint.x<<", "<<toPrint.y<<", "<<toPrint.z<<")\n";
}

inline float dot(float3 a, float3 b) {
    float3 r = a * b;
    return r.x + r.y + r.z;
}
inline float length(float3 v) {
    return sqrt(dot(v, v));
}
inline float3 normalize(float3 v) {
    return v / length(v);
}
inline float3 cross(float3 a, float3 b) {
    float3 r;
    r.x =  a.y*b.z-b.y*a.z;
    r.y =  -a.x*b.z+b.x*a.z;
    r.z =  a.x*b.y-b.x*a.y;
    return r;
}
#else
struct float3 {
    bool del;
    cl_float4* f;
    float3 operator+(float3 v) {
        float3 r;
        r.f->x = this->f->x + v.f->x;
        r.f->y = this->f->y + v.f->y;
        r.f->z = this->f->z + v.f->z;
        return r;
    }
    float3 operator+=(float3 v) {
        *this = v + *this;
        return *this;
    }
    float3 operator-=(float3 v) {
        *this = *this - v;
        return *this;
    }
    float3 operator-(float3 v) {
        float3 r;
        r.f->x = this->f->x - v.f->x;
        r.f->y = this->f->y - v.f->y;
        r.f->z = this->f->z - v.f->z;
        return r;
    }
    float3 operator*(float3 b) {
        float3 r;
        float3& a = *this;
        r.f->x = a.f->x * b.f->x;
        r.f->y = a.f->y * b.f->y;
        r.f->z = a.f->z * b.f->z;
        return r;
    }
    float3 operator*(ufpu_t n) {
        float3 r;
        r.f->x = f->x * n;
        r.f->y = f->y * n;
        r.f->z = f->z *n;
        return r;
    }
    float3 operator/(ufpu_t n) {
        float3 r;
        r.f->x = f->x / n;
        r.f->y = f->y / n;
        r.f->z = f->z / n;
        return r;
    }
    float3 operator/(float3 v) {
        float3 r;
        r.f->x = f->x / v.f->x;
        r.f->y = f->y / v.f->y;
        r.f->z = f->z / v.f->z;
        return v;
    }
    float3(cl_float4* f) {
        del = false;
        this->f = f;
    }
    float3() {
        del = true;
        f = new cl_float4;
        this->f->x = 0;
        this->f->y = 0;
        this->f->z = 0;
    }
    float3(float x, float y, float z) {
        del = true;
        f = new cl_float4;
        f->x = x;
        f->y = y;
        f->z = z;
    }
    float3& operator=(const float3& n) {
        f->x = n.f->x;
        f->y = n.f->y;
        f->z = n.f->z;
        return *this;
    }
    float3(const float3& n) {
        f = new cl_float4;
        f->x = n.f->x;
        f->y = n.f->y;
        f->z = n.f->z;
    }
    ~float3() {
        if (del)
            delete f;
    }
    float3& operator=(float f);
    inline void print() {
        std::cout<<"["<<f->x<<","<<f->y<<","<<f->z<<"]\n";
    }
};
inline void PrintVector(float3 toPrint) {
    std::cout<<"("<<toPrint.f->x<<", "<<toPrint.f->y<<", "<<toPrint.f->z<<")\n";
}

inline float dot(float3 a, float3 b) {
    float3 r = a * b;
    return r.f->x + r.f->y + r.f->z;
}
inline float length(float3 v) {
    return sqrt(dot(v, v));
}
inline float3 normalize(float3 v) {
    return v / length(v);
}
//TODO Implement this for OPENCL

inline float3 cross(float3 a, float3 b) {
    /*    float3 r;
        r.x =  a.y*b.z-b.y*a.z;
        r.y =  -a.x*b.z+b.x*a.z;
        r.z =  a.x*b.y-b.x*a.y;*/
    //return r;
    return a;
}

#endif

struct Color_t {
    int r;
    int g;
    int b;
};

struct ScreenPosition_t {
    int x;
    int y;
    int Depth;
};
}

#endif
