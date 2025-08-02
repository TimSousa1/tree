#include <stdio.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>

void usage(void) {
}

int print_dir(char *dirname, int max_lvls, int cur_lvl) {
    DIR *dirp = NULL;
    struct dirent *dir = NULL;
    int ret = 0;

    char next[1024] = {0};

    if (cur_lvl > max_lvls) return 0;

    strncpy(next, dirname, sizeof(next));
    strcat(next, "/");

    dirp = opendir(dirname);

    if (!dirp) {
        perror("opendir()");
        fprintf(stderr, "%s\n", dirname);
        return -1;
    }

    errno = 0;
    while((dir = readdir(dirp))) {
        if (dir->d_type == DT_REG) {
            for (int i = 0; i < cur_lvl; i++) printf("  ");
            printf("%s\n", dir->d_name);
        }
        if (dir->d_type == DT_DIR && strcmp(dir->d_name, ".") && strcmp(dir->d_name, "..")) {
            for (int i = 0; i < cur_lvl; i++) printf("  ");
            printf("%s\n", dir->d_name);
            ret = print_dir(strcat(next, dir->d_name), max_lvls, cur_lvl+1);
            memset(next+strlen(dirname)+1, 0, sizeof(next)-strlen(dirname)-1);
            if (ret) {
                closedir(dirp);
                return -1;
            }
        }
    }

    if (errno) {
        perror("readdir()");
        closedir(dirp);
        return -1;
    }

    closedir(dirp);
    return 0;
}

int main(int argc, char **argv) {
    char *dirname = ".";
    struct dirent *dir = NULL;

    if (argc == 2) dirname = argv[1];
    else if (argc > 2) {
        fprintf(stderr, "Too many arguments!\n");
        usage();
        return -1;
    }

    print_dir(dirname, 3, 0);

    return 0;
}
