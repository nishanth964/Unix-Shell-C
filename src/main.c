#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Flush after every printf
    setbuf(stdout, NULL);

    for (;;) {
        printf("$ ");

        // Captures the user's command in the "command" variable
        char input[100];
        fgets(input, 100, stdin);

        // Remove the trailing newline
        input[strlen(input) - 1] = '\0';

        // builtin exit command 
        if (strcmp(input, "exit") == 0 ) {
            break;
        }

        printf("%s: command not found\n", input);
    }

    return 0;
}
