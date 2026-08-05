
typedef struct FileWriter FileWriter;

struct FileWriter {

    int (*writeByteData)(FileWriter *fileWriter, byte *data, long long length);

    int (*writeStringBuffer)(FileWriter *fileWriter, char *data);

    int (*printfFile)(FileWriter *fileWriter, const char *format, ...);
};

FileWriter* createFileWriter(const char *filepath, char* mode);

void cloaseFileWriter(FileWriter *fileWriter);