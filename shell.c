#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <pwd.h>
#include <stdbool.h>
#include <sys/wait.h>

#define COMMANDS_NUMBER 6

char *commands[] = {"cd", "ls", "hexdump", "cp", "whoami", "cat"};

int main() {

//  ------set env variable------
    char *env[]= {"PATH=commands/", NULL};
// -----------------------------
//  ---Get the user information---
    struct passwd *usr;
    unsigned int uid;
    uid = geteuid();
    usr = getpwuid(uid);
// -----------------------------
//            --CLI--
    while(true) {
        char command[1024];
        char *args[100];
        printf("%s[%s]>", usr->pw_name, usr->pw_dir);
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0;
            //now the program has to cut the command in a list of token
            char *token = strtok(command, " ");
            int i = 0;
            while ((token != NULL)) {
                args[i] = token;
                i++;
            }
            bool found = false;
            for (ssize_t i = 0; i<COMMANDS_NUMBER; i++) {
                if (strcmp(commands[i], args[0]) == 0) {
                    pid_t pid = fork();
                    if (pid < 0) {
                        perror("Execution failed, not enough memory");
                    }
                    else if (pid == 0) {

                        execve(args[0], args, env);
                    }
                    else {
                        int status;
                        wait(&status);
                    }
                    break;
                }
            }
            if (!found) {
                puts("Command not found");
            }
        }
    }
    return 0;
}
