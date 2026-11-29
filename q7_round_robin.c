#include <stdio.h>

struct p { int id, at, bt, rt, ct, inq; };

int main() {
    int n, tq, done = 0, t = 0, f = 0, r = 0;
    float st = 0, sw = 0;
    printf("n tq: ");
    scanf("%d%d", &n, &tq);
    struct p a[n], s;
    int q[n + 1];
    for (int i = 0; i < n; i++) {
        a[i].id = i + 1;
        a[i].inq = 0;
        printf("p%d at bt: ", i + 1);
        scanf("%d%d", &a[i].at, &a[i].bt);
        a[i].rt = a[i].bt;
    }
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (a[i].at > a[j].at || (a[i].at == a[j].at && a[i].id > a[j].id))
                s = a[i], a[i] = a[j], a[j] = s;
    while (done < n) {
        if (f == r) {
            for (int i = 0; i < n; i++)
                if (!a[i].inq && a[i].rt > 0 && a[i].at <= t)
                    q[r] = i, r = (r + 1) % (n + 1), a[i].inq = 1;
            if (f == r) { t++; continue; }
        }
        int idx = q[f];
        f = (f + 1) % (n + 1);
        int d = a[idx].rt < tq ? a[idx].rt : tq;
        t += d;
        a[idx].rt -= d;
        for (int i = 0; i < n; i++)
            if (!a[i].inq && a[i].rt > 0 && a[i].at <= t)
                q[r] = i, r = (r + 1) % (n + 1), a[i].inq = 1;
        if (a[idx].rt > 0) q[r] = idx, r = (r + 1) % (n + 1);
        else a[idx].ct = t, done++;
    }
    printf("pid\tat\tbt\tct\ttat\twt\n");
    for (int i = 0; i < n; i++) {
        int tat = a[i].ct - a[i].at, wt = tat - a[i].bt;
        st += tat;
        sw += wt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", a[i].id, a[i].at, a[i].bt, a[i].ct, tat, wt);
    }
    printf("avg tat: %.2f\navg wt: %.2f\n", st / n, sw / n);
}
