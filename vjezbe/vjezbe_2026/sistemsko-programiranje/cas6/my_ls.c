#include <stdio.h>
#include <dirent.h>

int main() {

    DIR *dir = opendir(".");

    struct dirent *e;
    while(e = readdir(dir)) {
        char tip = 'f';
        if(e->d_type == 4) tip = 'd';
        if(e->d_type == 10) tip = 's';
        printf("%c %s\n", tip, e->d_name);
    }

    closedir(dir);

    return 0;
}