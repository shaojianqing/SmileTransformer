

void loadConfigExecutor(Command *command);

void loadModelExecutor(Command *command);

void saveModelExecutor(Command *command);

void showModelExecutor(Command *command);

void trainVocabExecutor(Command *command);

void showHelpExecutor(Command *command);

void quitExecutor(Command *command);

ConfirmState loadConfigRequireConfirm(Command *command);

ConfirmState loadModelRequireConfirm(Command *command);

ConfirmState saveModelRequireConfirm(Command *command);

ConfirmState trainVocabRequireConfirm(Command *command);

ConfirmState quitRequireConfirm(Command *command);