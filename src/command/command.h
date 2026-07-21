typedef struct Command Command;

typedef enum ConfirmState ConfirmState;

typedef void (*Executor)(Command *command);

typedef ConfirmState (*RequireConfirm)(Command *command);

enum ConfirmState {
    REQUIRED = 0,
    UNREQUIRED = 1,
    ERROR = 2
};

void initCommandConfig();

void showNetworkInfo();

void showCommandInfo();

void runCommandEvent();

String* getCommandName(Command *this);

String* getCommandParam(Command *this);