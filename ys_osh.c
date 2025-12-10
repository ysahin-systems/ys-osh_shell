#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_LINE 80
#define MAX_ARGS (MAX_LINE / 2 + 1)

int main(void)
{
    char input[MAX_LINE];
    char last_input[MAX_LINE] = "";
    int has_history = 0;
    char *args[MAX_ARGS];
    int should_run = 1;

    while (should_run) {
        printf("ys_osh>");
        fflush(stdout);

        if (fgets(input, MAX_LINE, stdin) == NULL) {
            break;
        }

        int len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }

        if (strlen(input) == 0) {
            continue;
        }

        if (strcmp(input, "exit") == 0) {
            should_run = 0;
            continue;
        }

        if (strcmp(input, "!!") == 0) {
            if (!has_history) {
                printf("No commands in history.\n");
                continue;
            } else {
                printf("%s\n", last_input);
                strcpy(input, last_input);
            }
        } else {
            strcpy(last_input, input);
            has_history = 1;
        }

        if (strlen(input) == 0) {
            continue;
        }

        int background = 0;
        int argc = 0;
        int input_redirect = 0;
        int output_redirect = 0;
        char *input_file = NULL;
        char *output_file = NULL;

        char *token = strtok(input, " ");
        while (token != NULL && argc < MAX_ARGS - 1) {
            if (strcmp(token, "&") == 0) {
                background = 1;
            } else if (strcmp(token, "<") == 0) {
                input_redirect = 1;
                token = strtok(NULL, " ");
                if (token != NULL) {
                    input_file = token;
                }
            } else if (strcmp(token, ">") == 0) {
                output_redirect = 1;
                token = strtok(NULL, " ");
                if (token != NULL) {
                    output_file = token;
                }
            } else {
                args[argc++] = token;
            }
            token = strtok(NULL, " ");
        }
        args[argc] = NULL;

        if (argc == 0) {
            continue;
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            continue;
        } else if (pid == 0) {
            if (input_redirect && input_file != NULL) {
                int fd = open(input_file, O_RDONLY);
                if (fd < 0) {
                    perror("open input");
                    _exit(1);
                }
                dup2(fd, STDIN_FILENO);
                close(fd);
            }

            if (output_redirect && output_file != NULL) {
                int fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd < 0) {
                    perror("open output");
                    _exit(1);
                }
                dup2(fd, STDOUT_FILENO);
                close(fd);
            }

            execvp(args[0], args);
            perror("execvp failed");
            _exit(1);
        } else {
            if (!background) {
                waitpid(pid, NULL, 0);
            }
        }
    }

    return 0;
}
