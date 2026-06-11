#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    DIR *dir;
    struct dirent *dircnt;
    switch (argc) {
        case 1: { //current dir
            char buffer[1024];
            getcwd(buffer, sizeof(buffer));
            dir = opendir(buffer); //actualdirectory
            break;
        }
        case 2: //ls argv[1] dir
            dir = opendir(argv[1]);
            break;
    }
    if (dir != NULL) {
        while ((dircnt = readdir(dir)) != NULL) {
            puts(dircnt->d_name);
        }
    }
    else {
        perror("Couldn't open directory");
        return 0;
    }
    closedir(dir);
    return 0;
}
