typedef struct BPETrainer BPETrainer;

struct BPETrainer {

    void (*preTrainLine)(BPETrainer *this, char *lineBuffer, int limit);

    void (*printWordStat)(BPETrainer *this);
};

BPETrainer *constructBPETrainer();