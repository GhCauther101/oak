#include <stdio.h>

int fop(const char *path){
    FILE *fp = fopen(path, "w");
    if (!fp){
        return 1;
    }
    fclose(fp);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("Usage: touch [path]...\n");

        return 0; 
    }

    for (int i = 1; i < argc; i++) {
        const char *path = argv[i];
        int fp_err = fop(path);
        if (fp_err) {
            perror(path);
        }
    }

    return 0;
}