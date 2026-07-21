typedef struct Matrix Matrix;

struct Matrix {

    int (*getRowCount)(Matrix *this);

    int (*getColumnCount)(Matrix *this);

    Vector* (*mulVector)(Matrix *this, Vector *vector);

    void (*addMatrix)(Matrix *this, Matrix *matrix);

    void (*subMatrix)(Matrix *this, Matrix *matrix);

    void (*mulNumber)(Matrix *this, float number);

    Matrix* (*mulMatrix)(Matrix *this, Matrix *matrix);

    float (*getValue)(Matrix *this, int row, int column);

    void (*setValue)(Matrix *this, int row, int column, float value);
};

Matrix* createMatrix(int rowCount, int columnCount, Generator generator);

void releaseMatrix(Matrix *matrix);