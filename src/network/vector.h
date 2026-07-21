
typedef struct Vector Vector;

typedef struct Matrix Matrix;

struct Vector {

    int (*getElementCount)(Vector *this);

    float (*mulScalar)(Vector *this, Vector *vector);

    Matrix* (*mulTensor)(Vector *this, Vector *target);

    Vector* (*mulHadamard)(Vector *this, Vector *vector);

    Vector* (*mulMatrixVector)(Vector *this, Matrix *matrix);

    void (*addVector)(Vector *this, Vector *vector);

    void (*addBias)(Vector *this, Bias *bias);

    void (*copyVector)(Vector *this, Vector *target);

    float (*getValue)(Vector *this, int index);

    void (*setValue)(Vector *this, int index, float value);
};

Vector* createVector(int count);

void releaseVector(Vector *this);
