#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define CHUNK_SIZE 65536 // 64 KB buffer

const char *get_filename(const char *path) {
    const char *slash = strrchr(path, '/');
    const char *backslash = strrchr(path, '\\');

    const char *last_sep = (slash > backslash) ? slash : backslash;

    return last_sep ? last_sep + 1 : path;
}

int print_file(const char *path, bool titled_output) {
    if (titled_output) {
        printf("File: %s\n\n", path);
    }

    FILE *fp = fopen(path, "r");
    if (!fp) {
        perror(path);
        return 1;
    }

    char buffer[CHUNK_SIZE + 1];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, CHUNK_SIZE, fp)) > 0) {
        buffer[bytes_read] = '\0';
        printf("%s", buffer);
    }

    if (ferror(fp)) {
        perror(path);
        fclose(fp);
        return 1;
    }

    fclose(fp);
    printf("\n\n");
    
}

int main(int argc, char *argv[]) {
    int start_arg_idx = 1;
    bool titled_output = false;

    if (start_arg_idx < argc && strcmp(argv[start_arg_idx], "-t") == 0) {
        titled_output = true;
        start_arg_idx++;
    }

    if (start_arg_idx >= argc) {
        const char *prog_name = get_filename(argv[0]);
        fprintf(stderr, "Usage: %s [-t] <file1> [file2 ...]\n\t-t - show file title", prog_name);
        return 1;
    }


    for(int i = start_arg_idx; i < argc; i++) {
        const char *path = argv[i];        
        print_file(path, titled_output);
    }

    return 0;
}