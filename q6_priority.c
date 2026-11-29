#include <stdio.h>

int main() {
    int n, done = 0, t = 0;
    float st = 0, sw = 0;
    printf("n: ");
    scanf("%d", &n);
    int at[n], bt[n], pr[n], v[n];
    for (int i = 0; i < n; i++) {
        v[i] = 0;
        printf("p%d at bt pr: ", i + 1);
        scanf("%d%d%d", &at[i], &bt[i], &pr[i]);
    }
    printf("pid\tat\tbt\tpr\tct\ttat\twt\n");
    while (done < n) {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (!v[i] && at[i] <= t && (idx < 0 || pr[i] < pr[idx] || (pr[i] == pr[idx] && at[i] < at[idx])))
                idx = i;
        if (idx < 0) { t++; continue; }
        t += bt[idx];
        v[idx] = 1;
        done++;
        int tat = t - at[idx], wt = tat - bt[idx];
        st += tat;
        sw += wt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", idx + 1, at[idx], bt[idx], pr[idx], t, tat, wt);
    }
    printf("avg tat: %.2f\navg wt: %.2f\n", st / n, sw / n);
}
