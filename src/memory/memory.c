#include <stdio.h>
#include <stdlib.h>
#include <memory.h>

#include "../common/common.h"
#include "../logger/logger.h"

#include "memory.h"

extern Logger logger;

Object* alloc(char *file, int line, int size) {
    Object *ptr = malloc(size);
    if (ptr == NULL) { 
        logger.fatal("memory allocation failure, file:%s,line:%d,size:%d.", file, line, size);
        exit(EXIT_FAILURE);
    }
    memset(ptr, 0, size);
    return ptr;  
}

void release(Object* ptr) {
    if (ptr != NULL) {
        free(ptr);
    }
}
