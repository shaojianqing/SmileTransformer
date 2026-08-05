

void loadConfigExecutor(Command *command);

void loadModelExecutor(Command *command);

void saveModelExecutor(Command *command);

void showModelExecutor(Command *command);

void trainVocabExecutor(Command *command);

void loadVocabExecutor(Command *command);

void saveVocabExecutor(Command *command);

void loadMergeExecutor(Command *command);

void saveMergeExecutor(Command *command);

void inputTextExecutor(Command *command);

void showHelpExecutor(Command *command);

void quitExecutor(Command *command);

ConfirmState loadConfigRequireConfirm(Command *command);

ConfirmState loadModelRequireConfirm(Command *command);

ConfirmState saveModelRequireConfirm(Command *command);

ConfirmState trainVocabRequireConfirm(Command *command);

ConfirmState loadVocabRequireConfirm(Command *command);

ConfirmState saveVocabRequireConfirm(Command *command);

ConfirmState loadMergeRequireConfirm(Command *command);

ConfirmState saveMergeRequireConfirm(Command *command);

ConfirmState quitRequireConfirm(Command *command);