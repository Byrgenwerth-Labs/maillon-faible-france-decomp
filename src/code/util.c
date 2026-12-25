// util.c -- loads a module of the IOP

#include "common.h"

/*
================
loadModule

Loads the IOP module moduleName, trying until it works.
================
*/
void loadModule(char *moduleName)
{
    while (sceSifLoadModule(moduleName, 0, "") < 0) {
        printf("Cannot load '%s'\n", moduleName);
    }
    printf("load '%s'\n", moduleName);
}
