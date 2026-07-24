#include <stdio.h>
#include <stdlib.h>

#include "../common/common.h"
#include "../common/constant.h"
#include "../memory/memory.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"

#include "filereader.h"

typedef FILE File;

typedef struct FileReaderImpl FileReaderImpl;

struct FileReaderImpl {

    FileReader base;

    File *file;
};

static Exception MemoryAllocException = {MemoryAllocExceptionType};

static char* readCharString(FileReader *this);

static byte* readByteBuffer(FileReader *this);

static int readLine(FileReader *this, char *buffer, int maximum);

static long long getFileSize(FileReader *this);

FileReader* createFileReader(const char *filepath, char* mode) {

    FileReaderImpl *impl = (FileReaderImpl*)allocate(sizeof(FileReaderImpl));
    if (impl != NULL) {
        impl->base.readLine = readLine;
        impl->base.readByteBuffer = readByteBuffer;
        impl->base.readCharString = readCharString;
        impl->base.getFileSize = getFileSize;

        impl->file = fopen(filepath, mode);
    } else {
        throw(&MemoryAllocException, "can not allocate memory for file reader creation.");
    }
    return (FileReader*)impl;
}

static char* readCharString(FileReader *this) {
    return NULL;
}

static byte* readByteBuffer(FileReader *this) {
    return NULL;
}

static int readLine(FileReader *this, char *buffer, int maximum) {
    
    assertNotNull(this, "file reader instance is null for reading line operation!");
    assertNotNull(buffer, "buffer instance is null for reading line operation!");

    FileReaderImpl *thisImpl = (FileReaderImpl*)this;

    int i = 0;
    while(true) {
        int ch = fgetc(thisImpl->file);
        if (ch == '\n' || ch == EOF) {
            break;
        }

        if (i == maximum) {
            buffer[i-1] = '\0';
            break;
        }

        buffer[i] = ch;
        i++;
    }
    buffer[i] = '\0';
    return i;
}

static long long getFileSize(FileReader *this) {
    return 0;
}