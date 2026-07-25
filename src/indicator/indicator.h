typedef struct Indicator Indicator;

struct Indicator {

    void (*startRunning)(Indicator *this, char *message);

    void (*stopRunning)(Indicator *this, char *messgae);
};

Indicator *createIndicator();