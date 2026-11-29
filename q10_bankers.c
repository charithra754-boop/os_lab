#include <stdio.h>

int main() {
    int n, m, k = 0;
    printf("n m: ");
    scanf("%d%d", &n, &m);
    int alloc[n][m], max[n][m], need[n][m], avail[m], f[n], seq[n];
    printf("alloc:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) scanf("%d", &alloc[i][j]);
    printf("max:\n");
    for (int i = 0; i < n; i++) {
        f[i] = 0;
        for (int j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
            need[i][j] = max[i][j] - alloc[i][j];
        }
    }
    printf("avail: ");
    for (int j = 0; j < m; j++) scanf("%d", &avail[j]);
    printf("need:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) printf("%d ", need[i][j]);
        printf("\n");
    }
    for (int c = 0; c < n; c++)
        for (int i = 0; i < n; i++)
            if (!f[i]) {
                int ok = 1;
                for (int j = 0; j < m; j++)
                    if (need[i][j] > avail[j]) { ok = 0; break; }
                if (ok) {
                    seq[k++] = i;
                    f[i] = 1;
                    for (int j = 0; j < m; j++) avail[j] += alloc[i][j];
                }
            }
    if (k < n) printf("unsafe\n");
    else {
        printf("safe sequence:");
        for (int i = 0; i < n; i++) printf(" p%d", seq[i]);
        printf("\n");
    }
}
