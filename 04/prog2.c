#include <stdio.h>
#include "dynamic_lib.h"

int main() {
    Lib lib;
    int cmd;
    int arg;
    
    if (!LibInit(&lib)) {
        printf("Ошибка инициализации\n");
        return 1;
    }
    
    printf("Программа 2: Runtime loading\n");
    printf("Команды: 0 - switch, 1 <K> - Pi, 2 <x> - E\n\n");
    
    while (scanf("%d", &cmd) == 1) {
        if (cmd == 0) {
            LibSwitch(&lib);
        }
        else if (cmd == 1) {
            scanf("%d", &arg);
            printf("Pi(%d) = %.8f\n", arg, lib.Pi(arg));
        }
        else if (cmd == 2) {
            scanf("%d", &arg);
            printf("E(%d) = %.8f\n", arg, lib.E(arg));
        }
    }
    
    LibClose(&lib);
    return 0;
}