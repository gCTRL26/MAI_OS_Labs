#include "dynamic_lib.h"
#include <dlfcn.h>
#include <stdio.h>

static int LoadLib(Lib* lib, const char* path) {
    LibClose(lib);
    
    lib->handle = dlopen(path, RTLD_LAZY);
    if (!lib->handle) {
        printf("Ошибка загрузки библиотеки %s\n", dlerror());
        return 0;
    }
    lib->Pi = (PiFunc)dlsym(lib->handle, "Pi");
    lib->E = (EFunc)dlsym(lib->handle, "E");

    if (!lib->Pi || !lib->E) {
        printf("Ошибка загрузки функций\n");
        return 0;
    }
    return 1;
}

int LibInit(Lib *lib) {
    lib->handle = NULL;
    lib->curr = 1;
    return LoadLib(lib, "./libcalc1.so");
}

void LibSwitch(Lib *lib) {
    if (lib->curr == 1) {
        if (LoadLib(lib, "./libcalc2.so")) {
            lib->curr = 2;
            printf("Change to lib2 (Vallice, fact)\n");
        }
    } else {
        if (LoadLib(lib, "./libclac1.so")) {
            lib->curr = 1;
            printf("Change to lib1 (Leybnits, limit)");
        }
    }
}

void LibClose(Lib *lib) {
    if (lib->handle) {
        dlclose(lib->handle);
    }
}