#include "matrix_file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define FRAME_BLOCK 1024

#define MAGIC_NUM 0x65A2


extern inline int mxFileIsGood(struct mx_file* f);
extern inline uint32_t mxGetNumEntities(struct mx_file* f);
extern inline uint32_t mxGetNumFrames(struct mx_file* f);
extern inline uint64_t mxGetFileSize(struct mx_file* f);

struct _mx_data_header {                                                            
    uint16_t magic_num;                                                          
    uint32_t num_points;                                                         
    uint64_t frame_num;                                                          
}; 


struct mx_file* mxOpenFile(FILE* file) {
    //Allocate space for the file handler
    struct mx_file* f = malloc(sizeof(struct mx_file));
    //Set the system file handler
    f->fp = file;
    //Set the frame buffer to NULL
    f->_fb = NULL;    
    //Read the file header and check for a magic number
    struct _mx_data_header h;
    fread(&h, sizeof(struct _mx_data_header), 1, f->fp);
    if (h.magic_num != MAGIC_NUM) {
        free(f);
        return NULL;
    }
    //Set the byte count to the size of the first frame read
    f->nb = sizeof(struct mx_entity) * h.num_points + 
                                                sizeof(struct _mx_data_header);
    //Allocate the frame index buffer and set its size
    f->_fi = malloc(sizeof(long int) * FRAME_BLOCK);
    f->_fis = FRAME_BLOCK;
    //Set the number of frames read
    f->nf = 1;
    //set the first index, as well as the number of points in the first frame
    f->_fi[0] = 0;
    f->ne = h.num_points;
    //Keep reading through the file until we reach the end.
    while (!feof(file)) {
        //Go to next frame point, save file pointer, and read in the header
        fseek(file, sizeof(struct mx_entity) * h.num_points, SEEK_CUR);
        long int p = ftell(file);
        fread(&h, sizeof(struct _mx_data_header), 1, f->fp); 
        //If there was an error return the current stuff
        if (h.magic_num != MAGIC_NUM) {
            f->good = 0;
            return f;
        }
        else {
            //If our frame index buffer is full, resize it
            if (f->nf >= f->_fis) {
                long int* n = malloc(sizeof(long int) * f->_fis * 2);
                memcpy(n, f->_fi, sizeof(long int) * f->_fis);
                f->_fis *= 2;
                free(f->_fi);
                f->_fi = n;
            }
            //Increment the buffer position and record the frame index and
            //the number of points
            f->_fi[f->nf++] = p;
            f->ne = h.num_points;
            //Add to the byte count
            f->nb += sizeof(struct mx_entity) * h.num_points + 
                                                sizeof(struct _mx_data_header);
        }
    }
    //If we made it to this point then the file is complete and good
    f->good = 1;
    return f;
}



//Closes the file pointer and frees the handler
int mxCloseFile(struct mx_file* f) {
    int err = fclose(f->fp);
    free(f);
    return err;
}

//grabs the structures from memory and puts them into the frame buffer
struct mx_entity* mxGetFrame(struct mx_file* f, int index) {
    //If the frame is out of bounds return null
    if (index >= f->nf) 
        return NULL;
    fseek(f->fp, f->_fi[index], SEEK_SET);
    struct _mx_data_header h;
    int c = fread(&h, sizeof(struct _mx_data_header), 1, f->fp);
    if (c != 1)
        return NULL;
    assert(h.magic_num == MAGIC_NUM);
    f->ne = h.num_points;
    if (f->_fb == NULL) {
        f->_fb = malloc(sizeof(struct mx_entity) * h.num_points);
    }
    else if (f->_fbs > h.num_points) {
        free(f->_fb);
        f->_fb = malloc(sizeof(struct mx_entity) * h.num_points);
    }
    c = fread(f->_fb, sizeof(struct mx_entity), h.num_points, f->fp);
    if (c != h.num_points)
        return NULL;
    return f->_fb;
}
