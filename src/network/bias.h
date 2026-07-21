typedef struct Bias Bias;

typedef struct Vector Vector;

struct Bias {

    int (*getElementCount)(Bias *this);

    void (*copyBias)(Bias *this, Vector *vector);

    void (*subBias)(Bias *this, Bias *bias);

    void (*mulNumber)(Bias *this, float number);

    float (*getValue)(Bias *this, int index);

    void (*setValue)(Bias *this, int index, float value);
};

Bias* createBias(int dimensionCount, Generator generator);

void releaseBias(Bias *this);