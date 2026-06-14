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
#include <signal.h>

#define COMMANDS_NUMBER 4
#define BUILTIN_COMMANDS_NUMBER 3

char *commands[] = {"ls", "hexdump", "cp", "cat"};

//----Built-in functions----
int cd(char *path[]); //change directory
int clear(char *path[]); //clears the CLI, even if it doesnt need any arg still it accepts *path[] to be listed in builtin_f_ptr[]
int whoami(char *path[]);

char *builtincomm[] = {"cd", "clear", "whoami"};
int (*builtin_f_ptr[])(char *args[]) = {cd, clear, whoami};
//--------------------------
//-----Signals Handling-----

void signal_handler(int sigint);
char n_currentdir[100]; //need this to print path after a signal handling (look in signal_handler function)
char n_currentuser[100]; //same as above

//--------------------------

int main() {

//  ------set env variable------
    char *env[]= {"PATH=commands/", NULL};
// -----------------------------
//  ---Get the user information---
    struct passwd *usr;
    unsigned int uid;
    uid = geteuid();
    usr = getpwuid(uid);

    char currentdir[100];
    char currentuser[100];
    strcpy(currentdir, usr->pw_dir);
    strcpy(currentuser, usr->pw_name);

//  ---signals handling---
    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);

    strcpy(n_currentdir, currentdir);
    strcpy(n_currentuser, currentuser);

// -----------------------------
//           ---CLI---
    shell:
    while(true) {
        char command[1024];
        char *args[100];
        printf("%s[%s]>", currentuser, currentdir);
        if (fgets(command, sizeof(command), stdin) != NULL && command[0] != '\n') {
            command[strcspn(command, "\n")] = 0; //cut the final "enter" key

            //now the program has to cut the command in a list of token
            char *token = strtok(command, " ");
            int i = 0;
            while ((token != NULL)) {
                args[i] = token;
                i++;
                token = strtok(NULL, " ");
            }
            args[i] = NULL; //closing the list

            //---COMMAND SEARH AND EXECUTION----
            bool found = false;

            //---first checks if the command is builtin
            if (strcmp("exit", args[0]) == 0) {
                exit(0);
            }
            for (ssize_t i = 0; i<BUILTIN_COMMANDS_NUMBER; i++) {
                if (strcmp(builtincomm[i], args[0]) == 0) {
                    builtin_f_ptr[i](args);
                    getcwd(currentdir, sizeof(currentdir)); //refresh dir

                    strcpy(n_currentdir, currentdir); //refresh global dir and user values for signal handling
                    strcpy(n_currentuser, currentuser);

                    goto shell; //no need to enter the following loop
                }
            }

            //then check for command in *commands[]
            for (ssize_t i = 0; i<COMMANDS_NUMBER; i++) {
                if (strcmp(commands[i], args[0]) == 0) {
                    found = true;
                    pid_t pid = fork();
                    if (pid < 0) {
                        perror("Execution failed, not enough memory");
                    }
                    else if (pid == 0) {

                        //Signals handling
                        struct sigaction son_sa;
                        son_sa.sa_handler = SIG_DFL;
                        sigemptyset(&son_sa.sa_mask);
                        son_sa.sa_flags = 0;
                        sigaction(SIGINT, &son_sa, NULL);
                        sigaction(SIGQUIT, &son_sa, NULL);

                        //now i need to make up the command path in commands/
                        char commpath[256];
                        snprintf(commpath, sizeof(commpath), "/home/%s/Desktop/programmiC/shell/commands/%s", currentuser, args[0]);
                        execve(commpath, args, env);
                        perror("Error: ");
                        exit(1);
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

//----Built-in functions----

int cd(char *path[]) {
    struct passwd *usr;
    unsigned int uid;
    uid = geteuid();
    usr = getpwuid(uid);
    if (path[1] == NULL) {
        chdir(usr->pw_dir);
        return 0;
    }
    if (chdir(path[1]) == -1) {
        printf("Can't find directory %s\n", path[1]);
    }
    return 0;
}

int clear(char *path[]) {
    printf("\033[H\033[2J\033[3J"); //ANSI escape sequence
    fflush(stdout);
    return 0;
}

int whoami(char *path[]){
    struct passwd *usr;
    unsigned int uid;
    uid = geteuid();
    usr = getpwuid(uid);
    puts(usr->pw_name);
    return 0;
}


//----Signal Handler----

void signal_handler(int sigint) {
    switch (sigint) {
        case SIGINT: printf("\n%s[%s]>", n_currentuser, n_currentdir); break;
        case SIGQUIT: printf("\n%s[%s]>", n_currentuser, n_currentdir); break;
        default: break;
    }
    fflush(stdout);
}

// ---Pipeline discover
/*
int pipeline_discover(char *command[]) {
    int i = 0;
    bool pipeline = false;
    while (command[i] != NULL) {
        strcmp(command[i], (char)'|');
    }
}
*/
