#include <stdio.h>
#include <dirent.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

void usage(void) {
    fprintf(stderr, "usage: ./a.out [-L levels] path\n");
}

int print_dir(char *dirname, unsigned long max_lvls, int cur_lvl) {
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

    int opt = 0;
    unsigned long max_lvls = 10;

    switch((opt = getopt(argc, argv, "L:h"))) {
        case 'L':
            errno = 0;
            max_lvls = strtoul(optarg, NULL, 10);
            if (errno) {
                fprintf(stderr, "Incorrect argument for option -L: \"%s\" must be a positive integer", optarg);
                usage();
                return -1;
            }
            break;

        case 'h':
            usage();
            return 0;

        case '?':
            usage();
            return -1;

        case ':':
            usage();
            return -1;

        default:
            break;
    }

    printf("%d", optind);
    if (optind < argc) dirname = argv[optind];

    print_dir(dirname, max_lvls, 0);

    return 0;
}
