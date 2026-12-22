#include <stdio.h>
#include <string.h>
// header files
#include "builtins.h"
#include "external_executor.h"

#define INPUT_SIZE 1024
#define MAX_ARGS 64

int main(int argc, char *argv[]) {
    // Silence unused parameter warnings when no args are give
    (void)argc;
    (void)argv;

    // Flush after every printf
    setbuf(stdout, NULL);

    // infinite shell loop - until exit or EOF
    for (;;) {
        printf("$ ");

        // Captures the user's command in the "input" variable
        char command[INPUT_SIZE];
        if (fgets(command, INPUT_SIZE, stdin) == NULL)
            break;

        // Remove trailing newline
        command[strcspn(command, "\n")] = '\0';

        // single & double -quote parser -->> i have little idea of how this parser works
        // copied this parser code to use as a blackbox
        char *args[MAX_ARGS];
        int argc_count = 0;
        int in_single = 0;
        int in_double = 0;
        char *p = command;

        while (*p != '\0' && argc_count < MAX_ARGS - 1) {
            while ((*p == ' ' || *p == '\t') && !in_single && !in_double) {
                p++;
            }
            if (*p == '\0')
                break;

            args[argc_count++] = p;
            char *write = p;

            while (*p != '\0' &&
                   (in_single || in_double || (*p != ' ' && *p != '\t'))) {
                if (*p == '\'' && !in_double) {
                    in_single = !in_single;
                } else if (*p == '"' && !in_single) {
                    in_double = !in_double;
                } else {
                    *write++ = *p;
                }
                p++;
            }

            if (*p != '\0')
                p++;
            *write = '\0';
        }
        args[argc_count] = NULL;

        // Check for unclosed quote
        if (in_single || in_double) {
            printf("Syntax error: unclosed quote\n");
            continue;
        }
    
        // skip empty lines and reprompt
        if (args[0] == NULL)
            continue;

        // is_builtin checks for the shell builtin - return bool
        // run_builtin runs the appropriate response
        if (is_builtin(args[0])) {
            run_builtin(args);
        } else {
            run_external(args);
        }
    }

    return 0;
}
