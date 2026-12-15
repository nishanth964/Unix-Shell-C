#ifndef EXTERNAL_EXECUTOR_H
#define EXTERNAL_EXECUTOR_H

// IMPORTANT --> should free memory every time it is being called 
char *find_path(const char *command);

void run_external(char **args);

#endif
