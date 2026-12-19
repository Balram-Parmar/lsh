#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

#include "lsh.h"

int lsh_launch(char **args)
{
    pid_t pid;
    int status;

    pid = fork();

    if (pid == 0) {
        /* Child process: replace ourselves with the requested program. */
        if (execvp(args[0], args) == -1) {
            perror("lsh");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        /* Error forking. */
        perror("lsh");
    } else {
        /* Parent process: wait for the child to exit or be killed. */
        for (;;) {
            pid_t wpid = waitpid(pid, &status, WUNTRACED);

            if (wpid == -1) {
                if (errno == EINTR) {
                    continue;
                }
                perror("lsh");
                break;
            }

            if (WIFEXITED(status) || WIFSIGNALED(status)) {
                break;
            }
        }
    }

    return 1;
}
