#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <windows.h>
void setup_console(void) {
    // Enable UTF-8 so ├──, └──, and │ render properly
    SetConsoleOutputCP(CP_UTF8);

    // Enable ANSI colors
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &dwMode)) {
        SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}
#else
void setup_console(void) {} // No-op on Linux/macOS
#endif

// Box-drawing glyphs
#define TEE   "├── "
#define ELBOW "└── "
#define PIPE  "│   "
#define SPACE "    "

// ANSI Colors
#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define YELLOW  "\x1b[33m"
#define BLUE    "\x1b[34m"
#define RESET   "\x1b[0m"

void print_fs_item(const char *name, int is_dir, const char *prefix, int is_last) {
    printf("%s%s", prefix, is_last ? ELBOW : TEE);
    if (is_dir) {
        printf(YELLOW "%s/" RESET "\n", name);
    } else {
        printf(GREEN "%s" RESET "\n", name);
    }
}

int walk(const char *path, const char *prefix) {
    DIR *dir = opendir(path);
    if (!dir) {
        perror("opendir");
        return 1;
    }

    // 1. Count valid entries so we know when to draw └── (ELBOW)
    struct dirent *dp;
    int total = 0;
    while ((dp = readdir(dir)) != NULL) {
        if (strcmp(dp->d_name, ".") != 0 && strcmp(dp->d_name, "..") != 0) {
            total++;
        }
    }

    // 2. Rewind and print entries
    rewinddir(dir);
    int current = 0;
    char full_path[1024];
    char next_prefix[1024];
    struct stat path_stat;

    while ((dp = readdir(dir)) != NULL) {
        const char *name = dp->d_name;

        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
            continue;
        }

        current++;
        int is_last = (current == total);

        snprintf(full_path, sizeof(full_path), "%s/%s", path, name);

        if (stat(full_path, &path_stat) == 0 && S_ISDIR(path_stat.st_mode)) {
            print_fs_item(name, 1, prefix, is_last);

            // Build prefix for child items and recurse
            snprintf(next_prefix, sizeof(next_prefix), "%s%s", prefix, is_last ? SPACE : PIPE);
            walk(full_path, next_prefix);
        } else {
            print_fs_item(name, 0, prefix, is_last);
        }
    }

    closedir(dir);
    return 0;
}

int main(int argc, char **argv) {
    setup_console();
    const char *path = "."; // default path is current dir

    if (argc > 1) {
        path = argv[1];
    }

    printf(YELLOW "%s" RESET "\n", path);
    return walk(path, "");
}
