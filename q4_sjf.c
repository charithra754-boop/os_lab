#include <stdio.h>

int main() {
    int n, done = 0, t = 0;
    float st = 0, sw = 0;
    printf("n: ");
    scanf("%d", &n);
    int at[n], bt[n], rt[n], ct[n];
    for (int i = 0; i < n; i++) {
        printf("p%d at bt: ", i + 1);
        scanf("%d%d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }
    while (done < n) {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (rt[i] > 0 && at[i] <= t && (idx < 0 || bt[i] < bt[idx] || (bt[i] == bt[idx] && at[i] < at[idx])))
                idx = i;
        if (idx < 0) { t++; continue; }
        int d = rt[idx];
        t += d;
        rt[idx] -= d;
        if (rt[idx] == 0) { ct[idx] = t; done++; }
    }
    printf("pid\tat\tbt\tct\ttat\twt\n");
    for (int i = 0; i < n; i++) {
        int tat = ct[i] - at[i], wt = tat - bt[i];
        st += tat;
        sw += wt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], ct[i], tat, wt);
    }
    printf("avg tat: %.2f\navg wt: %.2f\n", st / n, sw / n);
}
