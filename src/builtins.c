#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// header files
#include "builtins.h"

// All the builtin commands available for this shell
// important - Add builtin command name's to this array if they are being added
static const char *BUILTIN_COMMANDS[] = {"exit", "echo", "type", NULL};

// check for the builtin from the BUILTINS_COMMANDS array
bool is_builtin(const char *command) {
    for (int i = 0; BUILTIN_COMMANDS[i] != NULL; i++) {
        if (strcmp(BUILTIN_COMMANDS[i], command) == 0) {
            return true;
        }
    }
    return false;
}

// Run the matching command if it is a builtin
void run_builtin(char **args) {

    // exit command - programm terminates with success code 0
    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    // echo command - prints args excluding echo
    else if (strcmp(args[0], "echo") == 0) {
        for (int i = 1; args[i] != NULL; i++) {
            printf("%s ", args[i]);
        }
        printf("\n");
        return;
    }

    // type command - pritns path and tells if the command is builtin or not
    else if (strcmp(args[0], "type") == 0) {
        if (args[1] == NULL) {
            printf("type: missing argument\n");
            return;
        }

        if (is_builtin(args[1])) {
            printf("%s is a shell builtin\n", args[1]);
            return;
        }

        // gets a path and makes a copy
        char *path = getenv("PATH");
        if (path == NULL) {
            printf("%s: PATH environment variable is not set\n", args[1]);
            return;
        }

        // a writable copy of PATH
        char *path_copy = strdup(path);
        // check for successful allocation
        if (path_copy == NULL) {
            perror("strdup");
            return;
        }

        // Loop while the directory token is not NULL
        for (char *dir = strtok(path_copy, ":"); dir != NULL;
             dir = strtok(NULL, ":")) {

            char full_path[1024];
            snprintf(full_path, sizeof(full_path), "%s/%s", dir, args[1]);
            // if access is given 
            if (access(full_path, X_OK) == 0) {
                printf("%s is %s\n", args[1], full_path);
                free(path_copy);
                return;
            }
        }
        // free the memory - strdup internally allocates memory
        free(path_copy);

        printf("%s: not found\n", args[1]);
        return;
    }
}