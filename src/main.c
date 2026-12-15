#include <stdio.h>
#include <string.h>
// header files
#include "builtins.h"
#include "external_executor.h"

#define INPUT_SIZE 1024
#define MAX_ARGS 64

int main(int argc, char *argv[]) {
    // Silence unused parameter warnings
    (void)argc;
    (void)argv;

    // Flush after every printf
    setbuf(stdout, NULL);

    for (;;) {
        printf("$ ");

        // Captures the user's command in the "input" variable
        char command[INPUT_SIZE];
        // breaks on EOF
        if (fgets(command, INPUT_SIZE, stdin) == NULL)
            break;

        // Remove the trailing newline
        command[strcspn(command, "\n")] = '\0';

        // Split 'command' into words ('args')
        char *args[MAX_ARGS];
        int i = 0;

        char *word = strtok(command, " \t");
        while (word != NULL && i < MAX_ARGS - 1) {
            args[i++] = word;
            word = strtok(NULL, " \t");
        }

        args[i] = NULL;

        // If the user just pressed Enter on an empty line, skip
        if (args[0] == NULL)
            continue;

        // run command appropriate response
        if (is_builtin(args[0])) {
            run_builtin(args);
        } else {
            run_external(args);
        }
    }

    return 0;
}
