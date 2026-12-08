#include <stdio.h>
#include <sys/stat.h>
#ifdef _WIN32
    #include <direct.h>
    #define make_dir(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #define make_dir(path) mkdir(path, 0777)
#endif

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("Usage : mkdir [path]...\n");
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        const char *path = argv[i];
        if (mkdir(path) != 0) {
            perror(path);
            return 1;
        }
    }

    return 0;
}