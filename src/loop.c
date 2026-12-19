#include <stdio.h>
#include <stdlib.h>

#include "lsh.h"

void lsh_loop(void)
{
    char *line;
    char **args;
    int status;

    do {
        printf("> ");
        fflush(stdout);

        line = lsh_read_line();
        if (line == NULL) {
            /* EOF: leave the prompt line tidy and stop looping. */
            putchar('\n');
            break;
        }

        args = lsh_split_line(line);
        status = lsh_execute(args);

        free(args);
        free(line);
    } while (status);
}
