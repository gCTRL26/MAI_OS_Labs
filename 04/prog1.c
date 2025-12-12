#include "calc.h"
#include <stdio.h>

int main() {
    int cmd;
    int arg;
    printf("Программа 1: Compile-time linking\n");
    printf("Команды: 1 <K> - Pi, 2 <x> - E\n\n");

    while (scanf("%d", &cmd) == 1) {
        if (cmd == 1) {
            scanf("%d", &arg);
            printf("Pi(%d) = %.8f\n", arg, Pi(arg));
        } 
        else if (cmd == 2) {
            scanf("%d", &arg);
            printf("E(%d) = %.8f\n", arg, E(arg));
        }
    }
    
    return 0;
}