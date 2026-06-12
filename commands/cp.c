#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <err.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <libgen.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        puts("Not enough arguments");
        return 0;
    }

    // Opening file
    struct stat to_copy;
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) err(EXIT_FAILURE, "open");
    if (fstat(fd, &to_copy) == -1) err(EXIT_FAILURE, "fstat");

    // mapping file in memory
    char *addr = mmap(NULL, to_copy.st_size, PROT_READ, MAP_SHARED, fd, 0);
    if (addr == MAP_FAILED) err(EXIT_FAILURE, "addr");

    // checking if argv[2] exists and is a directory
    char *dest_filename = argv[2];
    struct stat dest_stat;
    if (stat(argv[2], &dest_stat) == 0 && S_ISDIR(dest_stat.st_mode)) {
        if (chdir(argv[2]) == -1) {
            err(EXIT_FAILURE, "chdir");
        }
        // basename() return only the final part of the path (that is filename)
        dest_filename = basename(argv[1]);
    }

    // creating destination file and coping the content of the original file
    mode_t mod = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;
    int fd2 = creat(dest_filename, mod);
    if (fd2 == -1) err(EXIT_FAILURE, "creat");
    if (write(fd2, addr, to_copy.st_size) == -1) {
        err(EXIT_FAILURE, "write");
    }

    munmap(addr, to_copy.st_size);
    close(fd);
    close(fd2);
    return 0;
}
