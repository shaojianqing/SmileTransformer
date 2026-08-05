typedef struct FileReader FileReader;

struct FileReader {

    char* (*readCharString)(FileReader *this);

    byte* (*readByteBuffer)(FileReader *this);

    int (*readLine)(FileReader *this, char *buffer, int maximum);

    long long (*getFileSize)(FileReader *this);
};

FileReader* createFileReader(const char *filepath, char* mode);

void closeFileReader(FileReader* reader);