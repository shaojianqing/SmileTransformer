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

static char* readCharString(FileReader *this);

static byte* readByteBuffer(FileReader *this);

static int readLine(FileReader *this, char *buffer, int maximum);

static long long getFileSize(FileReader *this);

FileReader* createFileReader(const char *filepath, char* mode) {

    FileReaderImpl *impl = (FileReaderImpl*)allocate(sizeof(FileReaderImpl));
    impl->base.readLine = readLine;
    impl->base.readByteBuffer = readByteBuffer;
    impl->base.readCharString = readCharString;
    impl->base.getFileSize = getFileSize;

    impl->file = fopen(filepath, mode);

    return (FileReader*)impl;
}

void closeFileReader(FileReader* reader) {
    FileReaderImpl *impl = (FileReaderImpl*)reader;

    fclose(impl->file);
}

static char* readCharString(FileReader *this) {
    FileReaderImpl *impl = (FileReaderImpl*)this;

    fseek(impl->file, 0, SEEK_END);
    long fileSize = ftell(impl->file);
    rewind(impl->file);

    char *buffer = (char *)allocate(fileSize + 1);
    long readSize = fread(buffer, 1, fileSize, impl->file);
    buffer[readSize] = '\0';

    return buffer;
}

static byte* readByteBuffer(FileReader *this) {
    FileReaderImpl *impl = (FileReaderImpl*)this;

    fseek(impl->file, 0, SEEK_END);
    long fileSize = ftell(impl->file);
    rewind(impl->file);

    byte *buffer = (byte *)allocate(fileSize);
    long readSize = fread(buffer, 1, fileSize, impl->file);

    return buffer;
}

static int readLine(FileReader *this, char *buffer, int maximum) {
    
    assertNotNull(this, "file reader instance is null for reading line operation!");
    assertNotNull(buffer, "buffer instance is null for reading line operation!");

    FileReaderImpl *thisImpl = (FileReaderImpl*)this;

    int i = 0;
    while(true) {
        int ch = fgetc(thisImpl->file);
        if (ch == EOF) {
            return -1;
        }
        
        if (ch == '\n') {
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
     FileReaderImpl *impl = (FileReaderImpl*)this;

    fseek(impl->file, 0, SEEK_END);
    long fileSize = ftell(impl->file);
    rewind(impl->file);

    return fileSize;
}