typedef struct BPETrainer BPETrainer;

struct BPETrainer {

    void (*startReadLine)(BPETrainer *this, char *filepath);

    void (*startTrainVocabulary)(BPETrainer *this);

    void (*printWordStat)(BPETrainer *this);
};

void initBPETrainerFacility();

BPETrainer *getBPETrainer();