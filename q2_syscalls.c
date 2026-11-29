#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/wait.h>

int main() {
    pid_t p = fork();
    if (p < 0) exit(1);
    if (p == 0) {
        printf("child pid: %d\n", getpid());
        DIR *d = opendir(".");
        if (!d) exit(1);
        struct dirent *e;
        while ((e = readdir(d))) printf("%s\n", e->d_name);
        closedir(d);
        exit(0);
    }
    wait(NULL);
    printf("parent pid: %d\n", getpid());
    exit(0);
}
