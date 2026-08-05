typedef struct BPETrainer BPETrainer;

struct BPETrainer {

    void (*startReadLine)(BPETrainer *this, char *filepath);

    void (*startTrainVocabulary)(BPETrainer *this);

    bool (*saveVocabulary)(BPETrainer *this, char *filepath);

    bool (*loadVocabulary)(BPETrainer *this, char *filepath);

    bool (*saveMergeRule)(BPETrainer *this, char *filepath);

    bool (*loadMergeRule)(BPETrainer *this, char *filepath);

    void (*printWordStat)(BPETrainer *this);
};

void initBPETrainerFacility();

BPETrainer *getBPETrainer();