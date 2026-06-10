#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <err.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc<2) {
        puts("Not enough arguments");
        return 0;
    }
    int fd;
    size_t lenght;
    char *addr;
    struct stat sb;
    fd = open(argv[1], O_RDONLY);

    if (fd == -1) err(EXIT_FAILURE, "open");
    if (fstat(fd, &sb) == -1) err(EXIT_FAILURE, "fstat");
    addr = mmap(NULL, sb.st_size, PROT_READ, MAP_SHARED, fd, 0);

    if (addr == MAP_FAILED) err(EXIT_FAILURE, "addr");

    for (ssize_t i = 0; i < sb.st_size; i++) {
        printf("%02X ", (unsigned char)addr[i]);
        if (i%20 == 0 && i > 0) puts("");
    }
    puts("");

    munmap(addr, sb.st_size);
    close(fd);
    return 0;
}
