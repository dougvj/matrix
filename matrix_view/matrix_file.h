#ifndef MATRIX_FILE_H
#define MATRIX_FILE_H
#include <inttypes.h>
#include <stdio.h>

//This structure contains the information on the entity
struct mx_entity {                                                              
    float x,y,z;                                                                 
};                                                                               

//Used as the entity which keeps track of file statistics and information
struct mx_file {
    long int* _fi; //frame index
    uint32_t _fis; //frame index size
    struct mx_entity* _fb; //entity frame buffer
    uint32_t _fbs; //frame buffer size
    uint32_t nf; //number of frames
    uint64_t ne; //number of entities (of last read)
    uint64_t nb; //number of bytes
    int good;
    FILE* fp; //file_pointer
};

//This opens a file from the given file pointer and returns NULL on error or
// a handler for future operations on the file otherwise.
struct mx_file* mxOpenFile(FILE* file);

//Returns the size of the file, f must not be null
inline uint64_t mxGetFileSize(struct mx_file* f) {
    return f->nb;
}

//returns the number of frames in the file, f must not be null
inline uint32_t mxGetNumFrames(struct mx_file* f) {
    return f->nf;
}

//returns the number of entities in the last frame read
inline uint32_t mxGetNumEntities(struct mx_file* f) {
    return f->ne;
}

//Returns whether the good flag is set or not
inline int mxFileIsGood(struct mx_file* f) {
    return f->good;
}

//Closes a file including the orinigal OS file handler
int mxCloseFile(struct mx_file* f);

//Returns the frame buffer with the given frame. 
struct mx_entity* mxGetFrame(struct mx_file* f, int index);

#endif
