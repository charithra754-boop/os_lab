#include <stdio.h>

int main() {
    int nb, np, frag = 0;
    printf("blocks processes: ");
    scanf("%d%d", &nb, &np);
    int b[nb], p[np], u[nb];
    printf("block sizes: ");
    for (int i = 0; i < nb; i++) scanf("%d", &b[i]), u[i] = 0;
    printf("process sizes: ");
    for (int i = 0; i < np; i++) scanf("%d", &p[i]);
    printf("proc\tsize\tblock\tfrag\n");
    for (int i = 0; i < np; i++) {
        int idx = -1;
        for (int j = 0; j < nb; j++)
            if (!u[j] && b[j] >= p[i] && (idx < 0 || b[j] < b[idx])) idx = j;
        if (idx < 0) printf("%d\t%d\tn/a\t-\n", i + 1, p[i]);
        else {
            u[idx] = 1;
            int f = b[idx] - p[i];
            frag += f;
            printf("%d\t%d\t%d\t%d\n", i + 1, p[i], idx + 1, f);
        }
    }
    printf("total internal frag: %d\n", frag);
}
