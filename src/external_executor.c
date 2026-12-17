#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
// header files
#include "external_executor.h"

// searches through all directories listed in ystem's PATH environment variable
// to locate an executable file matching 'command'
// reutrns null if failed or string for the path
char *find_path(const char *command) {
    if (command == NULL)
        return NULL;

    // gets a path and makes a copy
    char *path = getenv("PATH");
    if (path == NULL) {
        return NULL;
    }

    char *path_copy = strdup(path);
    // check for successful allocation
    if (path_copy == NULL) {
        perror("strdup");
        return NULL;
    }

    // Loop while the directory token is not NULL
    for (char *dir = strtok(path_copy, ":"); dir != NULL;
         dir = strtok(NULL, ":")) {

        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir, command);

        // if access is given
        if (access(full_path, X_OK) == 0) {
            free(path_copy);
            return strdup(full_path);
        }
    }
    // free the memory - strdup internally allocates memory
    free(path_copy);
    return NULL;
}

void run_external(char **args) {

    // Search PATH for the executable
    char *full_path = find_path(args[0]);
    if (full_path == NULL) {
        printf("%s: command not found\n", args[0]);
        return;
    }

    // child process
    pid_t pid = fork();

    // if forking is unseccessful
    if (pid < 0) {
        perror("fork");

        free(full_path);
        return;

        // if forking is successfull
    } else if (pid == 0) {
        execv(full_path, args);

        // execv only returns if an error occurred
        perror("execv");
        free(full_path);
        exit(1);

    } else {
        // Parent process: wait for the child to finish before showing '$ '
        // again
        int status;
        waitpid(pid, &status, 0);
        free(full_path);
    }
}