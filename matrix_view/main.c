#include <stdio.h>
#include <string.h>
#include "renderer.h"
#include "matrix_file.h"
#include "stdlib.h"

//System Vars
char* filename;
char* speed;
char* num;
#define RENDER_SCREEN 0x1
#define RENDER_VIDEO 0x2
#define RENDER_FRAME 0x3
#define SHOW_INFO 0x4
#define PREVIEW 0x5
int mode;

void print_help() {
    printf("Usage:\n");
    printf("\tmatrix_view <mode> [options] <filename>\n");
    printf("\tModes:\n");
    printf("\t\t-r <speed> Render scene at given FPS (attempt)\n");
    printf("\t\t-m <num> Render video file at given frame\n");
    printf("\t\t-f <num> Render single frame\n");
    printf("\t\t-p <frameskip> Render preview at given frameskip");
    printf("\t\t-i Print information and statistics\n");
}


void parse_arguments(int argc, char** argv) {
    if (strcmp(argv[1], "-r") == 0) {
        speed = argv[2];
        num = NULL;
        filename = argv[3];
        mode = RENDER_SCREEN;
    }
    else if (strcmp(argv[1], "-m") == 0) {
        speed = NULL;
        num = argv[2];
        filename = argv[3];
        mode = RENDER_VIDEO;
    }
    else if (strcmp(argv[1], "-f") == 0) {
        speed = NULL;
        num = argv[2];
        filename = argv[3];
        mode = RENDER_FRAME;
    }
    else if (strcmp(argv[1], "-i") == 0) {
        speed = NULL;
        num = NULL;
        filename = argv[2];
        mode = SHOW_INFO;
    }
    else if (strcmp(argv[1], "-p") == 0) {
        num = argv[2];
        filename = argv[3];
        mode = PREVIEW;
    }
    else {
        printf("Invalid Mode\n");
        print_help();
        exit(1);
    }
}

void print_numbytes(unsigned long num) {
    float on = num;
    float nn = on / 1024;
    int depth = 0;
    while (on > 1024) {
        on = nn;
        nn = on / 1024.0f;
        depth++;
    }
    const char* ext;
    switch(depth) {
        case 0:
            ext = " bytes";
        break;
        case 1:
            ext = " kilobytes";
        break;
        case 2:
            ext = " megabytes";
        break;
        case 3:
            ext = " gigabytes";
        break;
        case 4:
            ext = " terabytes";
        break;
        case 5:
            ext = " petabytes";
        default:
            ext = " too large!";
    }
   
    printf("%5.2f%s", on, ext);
}

void show_info(struct mx_file* f) {
    printf("number of frames: %u\n", mxGetNumFrames(f));
    printf("number of entities: %u\n", mxGetNumEntities(f));
    printf("file size: ");
    print_numbytes(mxGetFileSize(f));
    printf("\n");
}

void render_frame(struct mx_file* f, int frame_num, int single, int frameskip) {
    struct mx_entity* frame;
    while (1) {
        if (!single)
            frame_num += frameskip;
        frame = mxGetFrame(f, frame_num);
        if (frame == NULL) {
            printf("frame does not exist or fetch error.\n");
            return;
        }
        //printf("%u\n", frame_num);
        mxRenderFrame(frame, mxGetNumEntities(f));
        usleep(10000);
        mxRenderLoop();
    }
}

int main(int argc, char** argv) {
    if (argc < 3) {
        printf("Invalid Arguments.\n");
        print_help();
        exit(1);
    }
    parse_arguments(argc, argv); 
    printf("opening file...\n");
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("file cannot be opened\n");
        exit(1);
    }
    struct mx_file* f = mxOpenFile(fp);
    if (f == NULL) {
        printf("error while scanning file\n");
        exit(1);
    }
    switch (mode) {
        case SHOW_INFO:
            show_info(f);
        break;
        case RENDER_FRAME:
            render_frame(f, atoi(num), 1, 1);
        break;
        case RENDER_VIDEO:
            render_frame(f, atoi(num), 0, 1);
        break;
        case RENDER_SCREEN:
        break;
        case PREVIEW:
            render_frame(f, 0, 0, atoi(num));
        break;
    } 
}
