// calculator.c - the parent process. It does NO math:
// it only runs add / sub / mul / negate as child processes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

// check that text is a whole number like 7 or -3
int is_number(char *s)
{
    char *end;
    strtol(s, &end, 10);
    return *s != '\0' && *end == '\0';
}

int main(void)
{
    char line[256];
    char *words[10];

    while (1) {
        printf("calculator> ");
        fflush(stdout);

        // 1. read the command (Ctrl-D ends the program too)
        if (fgets(line, sizeof(line), stdin) == NULL)
            break;

        // split the line into words
        int count = 0;
        char *w = strtok(line, " \t\n");
        while (w != NULL && count < 10) {
            words[count++] = w;
            w = strtok(NULL, " \t\n");
        }

        if (count == 0)
            continue;                       // empty line

        if (strcmp(words[0], "exit") == 0)
            break;

        // 2. find which program to run and how many numbers it needs
        char *program;
        int needed;
        if (strcmp(words[0], "add") == 0)         { program = "./add";    needed = 2; }
        else if (strcmp(words[0], "sub") == 0)    { program = "./sub";    needed = 2; }
        else if (strcmp(words[0], "mul") == 0)    { program = "./mul";    needed = 2; }
        else if (strcmp(words[0], "negate") == 0) { program = "./negate"; needed = 1; }
        else {
            printf("Error: unknown command '%s'\n", words[0]);
            continue;
        }

        // 3. check the arguments
        if (count - 1 < needed) {
            printf("Error: missing arguments\n");
            continue;
        }
        if (count - 1 > needed) {
            printf("Error: too many arguments\n");
            continue;
        }
        int ok = 1;
        for (int i = 1; i <= needed; i++)
            if (!is_number(words[i]))
                ok = 0;
        if (!ok) {
            printf("Error: invalid number\n");
            continue;
        }

        // 4. create a child process
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            continue;
        }

        if (pid == 0) {
            // 5. child: replace itself with the math program
            if (needed == 2)
                execl(program, words[0], words[1], words[2], (char *)NULL);
            else
                execl(program, words[0], words[1], (char *)NULL);

            // we only get here if exec failed
            perror("exec failed");
            exit(127);
        }

        // 6. parent: wait for the child to finish
        int status;
        waitpid(pid, &status, 0);

        // 7. check how the child ended
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
            printf("[child succeeded]\n");
        else if (WIFEXITED(status))
            printf("[child failed, exit status %d]\n", WEXITSTATUS(status));
        else
            printf("[child ended abnormally]\n");
    }

    return 0;
}
