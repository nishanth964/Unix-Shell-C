#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// header files
#include "builtins.h"
#include "external_executor.h"

#define INPUT_SIZE 1024

// All the builtin commands available for this shell
// important - Add builtin command name's to this array if they are being added
static const char *BUILTIN_COMMANDS[] = {"exit", "echo", "type",
                                         "pwd",  "cd",   NULL};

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

        // Search PATH using find_path() from external_executor.c
        char *full_path = find_path(args[1]);
        if (full_path != NULL) {
            printf("%s is %s\n", args[1], full_path);
            free(full_path);
        } else {
            printf("%s: command not found\n", args[1]);
        }
        return;
    }

    // pwd - prints working directory
    else if (strcmp(args[0], "pwd") == 0) {
        // store current directory path is current_path and check using result
        char current_path[INPUT_SIZE];

        char *result = getcwd(current_path, sizeof(current_path));

        if (result != NULL) {
            printf("%s\n", current_path);
        } else {
            perror("pwd");
        }
        return;
    }

    // cd - handels directory navigation
    else if (strcmp(args[0], "cd") == 0) {
        // NULL if no  arguments are passed aftert cd
        if (args[1] == NULL) {
            printf("cd: missing argument\n");
            return;
        }

        char *path = args[1];

        // Handels if user want to navigate to home dir
        if (strcmp(path, "~") == 0) {
            path = getenv("HOME");
            if (path == NULL) {
                printf("cd: HOME not set\n");
                return;
            }
        }

        // Handels absolute and relative paths
        if (chdir(path) != 0) {
            printf("cd: %s: No such file or directory\n", args[1]);
        }
        return;
    }
}