#include <stdbool.h>
#include <stdio.h>
#include <string.h>
// header files
#include "builtins.h"
#include "external_executor.h"

#define INPUT_SIZE 1024
#define MAX_ARGS 64

int main(int argc, char *argv[]) {
    // Silence unused parameter warnings when no args are given
    (void)argc;
    (void)argv;

    // Flush after every printf
    setbuf(stdout, NULL);

    // infinite shell loop - until exit or EOF
    for (;;) {
        printf("$ ");

        // Captures the user's command in the "command" variable
        char command[INPUT_SIZE];
        if (fgets(command, INPUT_SIZE, stdin) == NULL)
            break;

        // Remove trailing newline
        command[strcspn(command, "\n")] = '\0';

        // Parser
        char *args[MAX_ARGS];
        int arg_count = 0;
        bool in_single = false;
        bool in_double = false;
        char *p = command;

        // prevent the parser from reading beyond the input string
        // prevent writing beyond the args array
        while (*p != '\0' && arg_count < MAX_ARGS - 1) {

            // skip when p pointing to spaces or tabs and when in quotes
            while ((*p == ' ' || *p == '\t') && !in_single && !in_double) {
                p++;
            }
            if (*p == '\0')
                break;

            // store p in args array (string)
            args[arg_count++] = p;
            char *write = p;

            // Keep reading characters until a space or tab is found outside
            // quotes or the end of the input is reached
            while (*p != '\0' &&
                   (in_single || in_double || (*p != ' ' && *p != '\t'))) {

                // skip backslash outside quotes
                if (*p == '\\' && !in_single && !in_double) {
                    p++;
                    if (*p != '\0') {
                        *write++ = *p;
                    } else {
                        break;
                    }

                    // handle backslashes inside double quotes
                } else if (*p == '\\' && in_double &&
                           (*(p + 1) == '"' || *(p + 1) == '\\')) {
                    p++;
                    *write++ = *p;
                } else if (*p == '\'' && !in_double) {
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
        args[arg_count] = NULL;

        if (in_single || in_double) {
            printf("Syntax error: unclosed quote\n");
            continue;
        }

        // skip empty lines and reprompt
        if (args[0] == NULL)
            continue;

        // is_builtin checks for the shell builtin - returns bool
        // run_builtin runs the appropriate response
        if (is_builtin(args[0])) {
            run_builtin(args);
        } else {
            run_external(args);
        }
    }

    return 0;
}
