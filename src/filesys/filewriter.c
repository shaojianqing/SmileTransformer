#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

#include "../common/common.h"
#include "../memory/memory.h"
#include "../exception/exception.h"
#include "../exception/assertion.h"

#include "filewriter.h"

typedef FILE File;

typedef struct FileWriterImpl FileWriterImpl;

struct FileWriterImpl {

    FileWriter base;

    File *file;
};

static int writeStringBuffer(FileWriter *fileWriter, char *data);

static int writeByteData(FileWriter *fileWriter, byte *data, long long length);

static int printfFile(FileWriter *fileWriter, const char *format, ...);

FileWriter* createFileWriter(const char *filepath, char* mode) {
    FileWriterImpl *impl = (FileWriterImpl*)allocate(sizeof(FileWriterImpl));
    impl->base.printfFile = printfFile;
    impl->base.writeByteData = writeByteData;
    impl->base.writeStringBuffer = writeStringBuffer;

    impl->file = fopen(filepath, mode);
    
    return (FileWriter*)impl;
}

void cloaseFileWriter(FileWriter *fileWriter) {
    FileWriterImpl *impl = (FileWriterImpl*)allocate(sizeof(FileWriterImpl));

    fclose(impl->file);
}

static int writeStringBuffer(FileWriter *fileWriter, char *data) {
    FileWriterImpl *impl = (FileWriterImpl*)fileWriter;

    int result = fputs(data, impl->file);
    result = fflush(impl->file);
    return result;
}

static int writeByteData(FileWriter *fileWriter, byte *data, long long length) {
    FileWriterImpl *impl = (FileWriterImpl*)fileWriter;

    int count = fwrite(data, sizeof(byte), length, impl->file);
    int result = fflush(impl->file);
    return result;
}

static int printfFile(FileWriter *fileWriter, const char *format, ...) {
    FileWriterImpl *impl = (FileWriterImpl*)fileWriter;
    
    char buffer[1024];
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);

    int count = fprintf(impl->file, "%s", buffer);
    int result = fflush(impl->file);
    return result;
}