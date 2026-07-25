typedef struct Thread Thread;

typedef Object* (*Runner)(Object *param);

struct Thread {

    void (*startThread)(Thread *this);

    void (*cancelThread)(Thread *this);
};

Thread* createThread(Runner runner, Object *param);

