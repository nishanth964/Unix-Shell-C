#ifndef BUILTINS_H
#define BUILTINS_H

#include <stdbool.h>

bool is_builtin(const char *command);

void run_builtin(char **args);

#endif