#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/wait.h>

int main() {
    int id = shmget(IPC_PRIVATE, 1024, IPC_CREAT | 0666);
    if (id < 0) exit(1);
    if (fork() == 0) {
        char *s = shmat(id, NULL, 0);
        printf("write: ");
        fgets(s, 1024, stdin);
        shmdt(s);
        exit(0);
    }
    wait(NULL);
    char *s = shmat(id, NULL, 0);
    printf("read: %s", s);
    shmdt(s);
    shmctl(id, IPC_RMID, NULL);
}
