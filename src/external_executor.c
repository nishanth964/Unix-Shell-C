#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
// header files
#include "external_executor.h"

char *find_path(const char *command) {
    if (command == NULL) return NULL;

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
