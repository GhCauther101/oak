#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

// Replace backslashes with forward slashes instead of deleting them
void normalize_slashes(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\\') {
            str[i] = '/';
        }
    }
}

int rename_file(const char *path, const char *target) {
    if (rename(path, target) != 0) {
        perror(path);
        return 1;
    }
    return 0;
}

int move_to_directory(const char *dir, const char *path) {
    const char *slash = strrchr(path, '/');
    const char *backslash = strrchr(path, '\\');
    const char *last_sep = (slash > backslash) ? slash : backslash;
    const char *name = last_sep ? last_sep + 1 : path;

    size_t path_len = strlen(dir) + strlen(name) + 2;
    char new_path[path_len];
    snprintf(new_path, path_len, "%s/%s", dir, name);
    normalize_slashes(new_path);

    if (rename(path, new_path) != 0) {
        perror(path);
        return 1;
    }

    return 0; // Added missing return
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: mv <path> <target>\n       mv <path>... <dir>\n");
        return 1;
    }

    const char *target = argv[argc - 1];
    int num_sources = argc - 2; // Number of files to move

    struct stat st;
    if (stat(target, &st) == 0) {
        // Target exists
        if (S_ISDIR(st.st_mode)) {
            // Target is a directory: move all source files into it
            for (int i = 1; i <= num_sources; i++) {
                if (move_to_directory(target, argv[i]) != 0) {
                    return 1;
                }
            }
            return 0;
        } else if (num_sources == 1) {
            // Target is an existing file and only 1 source given: overwrite it
            return rename_file(argv[1], target);
        } else {
            fprintf(stderr, "mv: target '%s' is not a directory\n", target);
            return 1;
        }
    } else if (errno == ENOENT && num_sources == 1) {
        // Target doesn't exist and only 1 source given: simple rename
        return rename_file(argv[1], target);
    } else {
        perror(target);
        return 1;
    }
}
