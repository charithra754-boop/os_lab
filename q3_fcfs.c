#include <stdio.h>

struct p { int id, at, bt; };

int main() {
    int n, t = 0;
    float st = 0, sw = 0;
    printf("n: ");
    scanf("%d", &n);
    struct p a[n], s;
    for (int i = 0; i < n; i++) {
        a[i].id = i + 1;
        printf("p%d at bt: ", i + 1);
        scanf("%d%d", &a[i].at, &a[i].bt);
    }
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i].at > a[j].at || (a[i].at == a[j].at && a[i].id > a[j].id))
                s = a[i], a[i] = a[j], a[j] = s;
    printf("pid\tat\tbt\tct\ttat\twt\n");
    for (int i = 0; i < n; i++) {
        if (t < a[i].at) t = a[i].at;
        t += a[i].bt;
        int tat = t - a[i].at, wt = tat - a[i].bt;
        st += tat;
        sw += wt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", a[i].id, a[i].at, a[i].bt, t, tat, wt);
    }
    printf("avg tat: %.2f\navg wt: %.2f\n", st / n, sw / n);
}
