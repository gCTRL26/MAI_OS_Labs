#pragma once

#include <dlfcn.h>


typedef float (*PiFunc)(int);
typedef float (*EFunc)(int);

typedef struct {
    void* handle;
    PiFunc Pi;
    EFunc E;
    int curr;
} Lib;

int LibInit(Lib* lib);
void LibSwitch(Lib* lib);
void LibClose(Lib* lib);