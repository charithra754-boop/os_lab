# operating systems lab (ai52) — cie question bank solutions & preparation guide

complete solutions and detailed explanations for the v semester operating systems (ai52) cie lab question bank.

## index

| # | file | topic |
|---|---|---|
| 1 | [q1_shell.sh](q1_shell.sh) | simple shell programs (`a`–`e`) |
| 2 | [q2_syscalls.c](q2_syscalls.c) | unix system calls (`opendir`, `readdir`, `closedir`, `fork`, `getpid`, `exit`) |
| 3 | [q3_fcfs.c](q3_fcfs.c) | cpu scheduling — fcfs |
| 4 | [q4_sjf.c](q4_sjf.c) | cpu scheduling — sjf (non-preemptive) |
| 5 | [q5_srtf.c](q5_srtf.c) | cpu scheduling — srtf (preemptive sjf) |
| 6 | [q6_priority.c](q6_priority.c) | cpu scheduling — priority (non-preemptive) |
| 7 | [q7_round_robin.c](q7_round_robin.c) | cpu scheduling — round robin |
| 8 | [q8_producer_consumer.c](q8_producer_consumer.c) | producer-consumer problem using semaphores |
| 9 | [q9_ipc_shm.c](q9_ipc_shm.c) | ipc using shared memory |
| 10 | [q10_bankers.c](q10_bankers.c) | banker's algorithm for deadlock avoidance |
| 11 | [q11_first_fit.c](q11_first_fit.c) | fixed partition memory allocation — first fit |
| 12 | [q12_best_fit.c](q12_best_fit.c) | fixed partition memory allocation — best fit |

---

## quick compile & run cheatsheet

```sh
bash q1_shell.sh
gcc q2_syscalls.c -o q2 && ./q2
gcc q3_fcfs.c -o q3 && ./q3
gcc q4_sjf.c -o q4 && ./q4
gcc q5_srtf.c -o q5 && ./q5
gcc q6_priority.c -o q6 && ./q6
gcc q7_round_robin.c -o q7 && ./q7
gcc q8_producer_consumer.c -pthread -o q8 && ./q8
gcc q9_ipc_shm.c -o q9 && ./q9
gcc q10_bankers.c -o q10 && ./q10
gcc q11_first_fit.c -o q11 && ./q11
gcc q12_best_fit.c -o q12 && ./q12
```

---

## cpu scheduling core formulas

for every scheduling question (questions 3–7), these standard definitions apply:

- **arrival time (`at`)**: time at which the process enters the ready queue.
- **burst time (`bt`)**: total cpu execution time required by the process.
- **completion time (`ct`)**: time at which the process finishes execution.
- **turnaround time (`tat`)**: total time from arrival to completion: `tat = ct - at`.
- **waiting time (`wt`)**: total time spent waiting in the ready queue: `wt = tat - bt`.
- **average tat / wt**: sum of individual `tat` (or `wt`) divided by `n`.

---

## 1. simple shell programs (`q1_shell.sh`)

### question
write shell programs for:
- `a.` even or odd
- `b.` leap year
- `c.` factorial
- `d.` swap two integers
- `e.` split and join a string

### source code
```bash
#!/bin/bash
# a. even or odd
read -p "a) number: " n
((n%2))&&echo odd||echo even
# b. leap year
read -p "b) year: " y
((y%400==0||(y%4==0&&y%100)))&&echo leap||echo not leap
# c. factorial
read -p "c) number: " n
f=1
for((i=2;i<=n;i++));do ((f*=i));done
echo $f
# d. swap two integers
read -p "d) two integers: " a b
t=$a;a=$b;b=$t
echo "$a $b"
# e. split and join a string
read -p "e) string: " s
read -p "split delimiter: " d
read -p "join delimiter: " j
IFS=$d read -ra arr<<<"$s"
printf "%s\n" "${arr[@]}"
(IFS=$j;echo "${arr[*]}")
```

### run
```sh
bash q1_shell.sh
```

### detailed explanation
- **`#!/bin/bash`**: shebang telling the os to execute the script using `bash` (needed for `((...))`, C-style `for`, and `read -ra` arrays).
- **sub-question a (even or odd)**:
  - `read -p "a) number: " n` prompts and reads an integer into `n`.
  - `((n%2))` evaluates arithmetic `n % 2`. in bash arithmetic evaluation, a non-zero result (1 or -1 for negative odd numbers) gives exit status `0` (true), triggering `&& echo odd`; `0` gives exit status `1` (false), triggering `|| echo even`.
- **sub-question b (leap year)**:
  - a year is a leap year if divisible by `400`, **or** divisible by `4` and **not** divisible by `100`.
  - `y%100` inside `((...))` is truthy whenever `y % 100 != 0`.
  - e.g., `2000` -> leap, `1900` -> not leap, `2024` -> leap.
- **sub-question c (factorial)**:
  - initializes `f=1` (handles `0! = 1` and `1! = 1` automatically because the loop starts at `i=2`).
  - `for((i=2;i<=n;i++));do ((f*=i));done` multiplies `f` by each integer up to `n`.
- **sub-question d (swap two integers)**:
  - `read -p "..." a b` reads two space-separated integers into `a` and `b`.
  - `t=$a;a=$b;b=$t` swaps via a temporary variable `t` (safe from integer overflow unlike arithmetic xor/add-sub tricks).
- **sub-question e (split and join a string)**:
  - `IFS=$d read -ra arr<<<"$s"`: `IFS` (internal field separator, a required uppercase bash built-in) is scoped only to `read` so the shell's global `IFS` stays untouched. `-r` prevents backslash escaping; `-a arr` splits the here-string `<<<"$s"` into array `arr`.
  - `printf "%s\n" "${arr[@]}"` prints each split token on its own line.
  - `(IFS=$j;echo "${arr[*]}")`: inside a subshell `( ... )`, `IFS` is set to the join delimiter `j`, and `"${arr[*]}"` expands all array elements joined by the first character of `IFS`. running it in a subshell avoids mutating `IFS` in the parent script.

### sample output
input: `7`, `2024`, `5`, `10 20`, `a:b:c`, `:`, `-`
```text
odd
leap
120
20 10
a
b
c
a-b-c
```

### viva points
- what is `IFS`? internal field separator used by the shell for word splitting and `"${arr[*]}"` joining.
- difference between `"${arr[@]}"` and `"${arr[*]}"`? `[@]` expands each element as a separate word; `[*]` joins all elements into a single string separated by the first character of `IFS`.
- difference between `[ ... ]` and `(( ... ))`? `[ ... ]` is the `test` command for string/file/numeric comparisons; `(( ... ))` is bash c-style integer arithmetic.

---

## 2. unix system calls (`q2_syscalls.c`)

### question
program for system calls of unix operating systems (`opendir`, `readdir`, `closedir`, `fork`, `getpid`, `exit`).

### source code
```c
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
```

### compile & run
```sh
gcc q2_syscalls.c -o q2 && ./q2
```

### detailed explanation
- **`fork()`** (`<unistd.h>`): creates a duplicate child process. returns `-1` on failure, `0` inside the child process, and the child's pid (`> 0`) inside the parent process.
- **`getpid()`** (`<unistd.h>`): returns the process id (`pid_t`) of the calling process.
- **`opendir(".")`** (`<dirent.h>`): opens the current working directory stream and returns a `DIR *` pointer (or `NULL` on error).
- **`readdir(d)`** (`<dirent.h>`): reads the next directory entry and returns `struct dirent *`, whose `d_name` field holds the entry filename (`.` and `..` included). returns `NULL` when no entries remain.
- **`closedir(d)`** (`<dirent.h>`): closes the directory stream and releases its file descriptor.
- **`wait(NULL)`** (`<sys/wait.h>`): blocks the parent until the child terminates so the child's output completes before the parent prints and no zombie process remains.
- **`exit(status)`** (`<stdlib.h>`): terminates the process immediately, flushing stdio buffers and returning `status` (`0` for success, `1` for error) to the parent/os.

### sample output
```text
child pid: 37
.
..
.git
OS Lab QB - CIE 2026.docx
q1_shell.sh
...
parent pid: 36
```

### viva points
- what is the difference between `exit()` and `_exit()`? `exit()` (c library) flushes stdio buffers and runs `atexit` handlers before calling `_exit()`, whereas `_exit()` terminates immediately in the kernel.
- what is a zombie vs orphan process? a zombie has terminated (`exit`) but its parent hasn't called `wait()`; an orphan's parent died before it, so `init`/pid 1 adopts it.

---

## 3. cpu scheduling — fcfs (`q3_fcfs.c`)

### question
implement first-come, first-served (fcfs) cpu scheduling algorithm.

### source code
```c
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
```

### compile & run
```sh
gcc q3_fcfs.c -o q3 && ./q3
```

### detailed explanation
- **sorting by arrival time**: processes are sorted in ascending order of `at`, breaking ties by original `id` (`a[i].at == a[j].at && a[i].id > a[j].id`) so fcfs runs accurately even if input is unsorted.
- **idle time handling**: `if (t < a[i].at) t = a[i].at;` fast-forwards the cpu clock `t` to the next arrival when the cpu is idle.
- **non-preemptive execution**: each process runs to completion (`t += a[i].bt`), making its completion time `ct = t`.
- **metrics**: `tat = ct - at`, `wt = tat - bt`, accumulated into `st` and `sw` for averages.

### sample input & output
input: `3`, `(0,4)`, `(1,3)`, `(2,1)`
```text
pid	at	bt	ct	tat	wt
1	0	4	4	4	0
2	1	3	7	6	3
3	2	1	8	6	5
avg tat: 5.33
avg wt: 2.67
```

### viva points
- what is the convoy effect in fcfs? short cpu-bound processes get stuck waiting behind one long cpu-bound process, inflating average waiting time.
- is fcfs preemptive or non-preemptive? strictly non-preemptive.

---

## 4. cpu scheduling — sjf (`q4_sjf.c`)

### question
implement shortest job first (sjf) cpu scheduling algorithm (non-preemptive).

### source code
```c
#include <stdio.h>

int main() {
    int n, done = 0, t = 0;
    float st = 0, sw = 0;
    printf("n: ");
    scanf("%d", &n);
    int at[n], bt[n], v[n];
    for (int i = 0; i < n; i++) {
        v[i] = 0;
        printf("p%d at bt: ", i + 1);
        scanf("%d%d", &at[i], &bt[i]);
    }
    printf("pid\tat\tbt\tct\ttat\twt\n");
    while (done < n) {
        int idx = -1;
        for (int i = 0; i < n; i++)
            if (!v[i] && at[i] <= t && (idx < 0 || bt[i] < bt[idx] || (bt[i] == bt[idx] && at[i] < at[idx])))
                idx = i;
        if (idx < 0) { t++; continue; }
        t += bt[idx];
        v[idx] = 1;
        done++;
        int tat = t - at[idx], wt = tat - bt[idx];
        st += tat;
        sw += wt;
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", idx + 1, at[idx], bt[idx], t, tat, wt);
    }
    printf("avg tat: %.2f\navg wt: %.2f\n", st / n, sw / n);
}
```

### compile & run
```sh
gcc q4_sjf.c -o q4 && ./q4
```

### detailed explanation
- **`v[n]` array**: tracks whether process `i` has already executed (`0` = pending, `1` = completed).
- **selection step**: inside `while (done < n)`, scans all uncompleted processes that have already arrived (`at[i] <= t`) and picks `idx` with the smallest burst time `bt[i]`. ties in `bt` break by earlier arrival `at[i]` (and then lower index/pid).
- **idle cpu**: if no process has arrived yet (`idx < 0`), `t++` advances time until a process arrives.
- **execution**: runs `idx` completely (`t += bt[idx]`), marks `v[idx] = 1`, increments `done`, and computes `tat` and `wt`.

### sample input & output
input: `4`, `(0,6)`, `(1,8)`, `(2,7)`, `(3,3)`
```text
pid	at	bt	ct	tat	wt
1	0	6	6	6	0
4	3	3	9	6	3
3	2	7	16	14	7
2	1	8	24	23	15
avg tat: 12.25
avg wt: 6.25
```

### viva points
- why is sjf optimal? among all non-preemptive algorithms, sjf provably minimizes average waiting time for a given set of ready processes.
- what is the main drawback of sjf? starvation of long jobs if short jobs keep arriving, plus future burst times cannot be known exactly (they are predicted using exponential averaging).

---

## 5. cpu scheduling — srtf (`q5_srtf.c`)

### question
implement shortest remaining time first (srtf) cpu scheduling algorithm (preemptive sjf).

### source code
```c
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
            if (rt[i] > 0 && at[i] <= t && (idx < 0 || rt[i] < rt[idx]))
                idx = i;
        t++;
        if (idx < 0) continue;
        if (--rt[idx] == 0) {
            ct[idx] = t;
            done++;
        }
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
```

### compile & run
```sh
gcc q5_srtf.c -o q5 && ./q5
```

### detailed explanation
- **`rt[n]` (remaining time)**: initialized to `bt[i]`. unlike non-preemptive sjf, the scheduler re-evaluates at every single time unit `t`.
- **preemption**: at each unit `t`, selects the arrived (`at[i] <= t`), unfinished (`rt[i] > 0`) process with minimum `rt[i]`. if a newly arrived process has smaller burst time than the currently running process's remaining time, it preempts it automatically on the next tick.
- **completion**: `t` increments by 1; if `--rt[idx] == 0`, the process finished at `t`, so `ct[idx] = t` and `done++`.
- **tie-breaking**: strict `<` keeps the currently lower-indexed/earlier process on a tie, avoiding unnecessary context switches.

### sample input & output
input: `4`, `(0,8)`, `(1,4)`, `(2,9)`, `(3,5)`
```text
pid	at	bt	ct	tat	wt
1	0	8	17	17	9
2	1	4	5	4	0
3	2	9	26	24	15
4	3	5	10	7	2
avg tat: 13.00
avg wt: 6.50
```

### viva points
- how does srtf differ from sjf? sjf makes scheduling decisions only when the cpu becomes free; srtf also re-evaluates whenever a new process arrives (or every time unit).
- can srtf cause starvation? yes, long processes may wait indefinitely if shorter jobs arrive continuously.

---

## 6. cpu scheduling — priority (`q6_priority.c`)

### question
implement priority cpu scheduling algorithm.

### source code
```c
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
```

### compile & run
```sh
gcc q6_priority.c -o q6 && ./q6
```

### detailed explanation
- **priority convention**: uses the standard unix/textbook convention where **a smaller integer means higher priority** (`1` > `2` > `3`).
- **selection**: among unvisited processes with `at[i] <= t`, chooses the one with minimum `pr[i]`; equal priority breaks ties by earlier arrival time `at[i]`, then process order.
- **non-preemptive run**: adds `bt[idx]` to `t`, marks `v[idx] = 1`, prints metrics, and updates averages.

### sample input & output
input: `4`, `(0,5,2)`, `(1,3,1)`, `(2,8,4)`, `(3,6,3)`
```text
pid	at	bt	pr	ct	tat	wt
1	0	5	2	5	5	0
2	1	3	1	8	7	4
4	3	6	3	14	11	5
3	2	8	4	22	20	12
avg tat: 10.75
avg wt: 5.25
```

### viva points
- what problem does priority scheduling suffer from and how is it fixed? indefinite blocking (**starvation**) of low-priority processes; fixed using **aging** (gradually increasing the priority of waiting processes over time).

---

## 7. cpu scheduling — round robin (`q7_round_robin.c`)

### question
implement round robin cpu scheduling algorithm.

### source code
```c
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
```

### compile & run
```sh
gcc q7_round_robin.c -o q7 && ./q7
```

### detailed explanation
- **circular ready queue `q[n + 1]`**: uses size `n + 1` with front `f` and rear `r` so it never overflows (`f == r` means empty; at most `n` processes sit in the queue at once).
- **initial sort by `at`**: ensures whenever `t` jumps forward by `d`, iterating `i` from `0` to `n - 1` enqueues newly arrived processes in exact arrival order.
- **quantum execution**: `d = min(rt[idx], tq)`. advances `t += d` and subtracts `d` from `rt[idx]`.
- **enqueue order**: any process that arrived during `[t_old, t]` (`!inq && rt > 0 && at <= t`) is enqueued **before** the preempted process `idx` is pushed back to the tail—matching textbook round robin semantics.
- **idle cpu**: if the ready queue is empty (`f == r`), scans for processes at `t`, and if none have arrived yet, increments `t++`.

### sample input & output
input: `4 2`, `(0,5)`, `(1,4)`, `(2,2)`, `(4,1)`
```text
pid	at	bt	ct	tat	wt
1	0	5	12	12	7
2	1	4	11	10	6
3	2	2	6	4	2
4	4	1	9	5	4
avg tat: 7.75
avg wt: 4.75
```

### viva points
- how does time quantum `tq` affect round robin? if `tq` is very large, rr behaves like fcfs; if `tq` is very small, context-switch overhead dominates.
- why is round robin ideal for time-sharing systems? every ready process gets bounded response time without starvation.

---

## 8. producer-consumer problem using semaphores (`q8_producer_consumer.c`)

### question
implement the producer-consumer problem using semaphores.

### source code
```c
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

int buf[5], in = 0, out = 0, n;
sem_t empty, full, mutex;

void *prod(void *arg) {
    for (int i = 1; i <= n; i++) {
        sem_wait(&empty);
        sem_wait(&mutex);
        buf[in] = i;
        printf("produced %d at %d\n", i, in);
        in = (in + 1) % 5;
        sem_post(&mutex);
        sem_post(&full);
    }
    return NULL;
}

void *cons(void *arg) {
    for (int i = 1; i <= n; i++) {
        sem_wait(&full);
        sem_wait(&mutex);
        printf("consumed %d at %d\n", buf[out], out);
        out = (out + 1) % 5;
        sem_post(&mutex);
        sem_post(&empty);
    }
    return NULL;
}

int main() {
    pthread_t p, c;
    printf("items: ");
    scanf("%d", &n);
    sem_init(&empty, 0, 5);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);
    pthread_create(&p, NULL, prod, NULL);
    pthread_create(&c, NULL, cons, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);
}
```

### compile & run
```sh
gcc q8_producer_consumer.c -pthread -o q8 && ./q8
```

### detailed explanation
- **bounded circular buffer**: `buf[5]` with write index `in` and read index `out`, advancing modulo `5`.
- **three posix semaphores**:
  - `empty` (counting semaphore, initial value `5`): tracks free slots; producer blocks on `sem_wait(&empty)` when the buffer is full.
  - `full` (counting semaphore, initial value `0`): tracks filled slots; consumer blocks on `sem_wait(&full)` when the buffer is empty.
  - `mutex` (binary semaphore, initial value `1`): provides mutual exclusion around critical-section updates to `buf`, `in`, and `out`.
- **lock ordering (deadlock prevention)**: both threads acquire the counting semaphore (`empty` or `full`) **before** `mutex`. reversing this order (`mutex` first) causes deadlock when the buffer becomes full or empty.
- **thread lifecycle**: `pthread_create` spawns `prod` and `cons` concurrently; `pthread_join` waits for both to finish before `sem_destroy` cleans up.

### sample input & output
input: `6`
```text
produced 1 at 0
produced 2 at 1
produced 3 at 2
produced 4 at 3
produced 5 at 4
consumed 1 at 0
consumed 2 at 1
consumed 3 at 2
consumed 4 at 3
consumed 5 at 4
produced 6 at 0
consumed 6 at 0
```
*(exact interleaving between producer and consumer depends on os thread scheduling, but total items produced/consumed and slot order remain strictly consistent.)*

### viva points
- what happens if `sem_wait(&mutex)` is placed before `sem_wait(&empty)`? if the buffer is full, the producer holds `mutex` while sleeping on `empty`, preventing the consumer from ever entering the critical section to free a slot -> **deadlock**.
- what does `pshared = 0` in `sem_init(&s, 0, val)` mean? the semaphore is shared between threads of the same process (non-zero shares across processes in shared memory).

---

## 9. ipc using shared memory (`q9_ipc_shm.c`)

### question
implement inter-process communication (ipc) using shared memory.

### source code
```c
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
```

### compile & run
```sh
gcc q9_ipc_shm.c -o q9 && ./q9
```

### detailed explanation
- **`shmget(IPC_PRIVATE, 1024, IPC_CREAT | 0666)`**: allocates a 1024-byte system v shared memory segment in kernel space with read/write permissions (`0666`) and returns its identifier `id`. `IPC_PRIVATE` creates a unique segment guaranteed not to collide with existing keys (ideal for related `fork()` processes).
- **child writer**: attaches the segment into its virtual address space via `shmat(id, NULL, 0)` (kernel chooses the virtual address), reads a line directly into the shared buffer with `fgets`, detaches via `shmdt(s)`, and exits.
- **parent reader**: `wait(NULL)` synchronizes so the parent attaches only after the child finishes writing, prints the shared string, detaches via `shmdt(s)`, and marks the segment for removal with `shmctl(id, IPC_RMID, NULL)`.

### sample input & output
input: `hello shared memory`
```text
write: read: hello shared memory
```

### viva points
- why is shared memory the fastest ipc mechanism? after initial `shmat()` page-table mapping, processes read/write directly in ram without copying data through the kernel on each message (unlike pipes or message queues).
- what happens if you forget `shmctl(id, IPC_RMID, NULL)`? system v shared memory persists in the kernel even after all processes exit until removed (`ipcrm`) or reboot.

---

## 10. banker's algorithm for deadlock avoidance (`q10_bankers.c`)

### question
implement banker's algorithm for deadlock avoidance.

### source code
```c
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
```

### compile & run
```sh
gcc q10_bankers.c -o q10 && ./q10
```

### detailed explanation
- **data structures**:
  - `alloc[n][m]`: resources currently held by each of the `n` processes across `m` resource types.
  - `max[n][m]`: maximum demand of each process.
  - `need[i][j] = max[i][j] - alloc[i][j]`: remaining resources each process may still request.
  - `avail[m]`: currently free instances of each resource (acts as `work` vector during the safety check).
  - `f[n]`: finish flag (`0` = unfinished, `1` = can finish).
- **safety algorithm**:
  - repeats up to `n` passes looking for any unfinished process `i` whose entire `need[i]` vector is `<= avail`.
  - if found, simulates process `i` completing and releasing its resources: `avail[j] += alloc[i][j]`, sets `f[i] = 1`, and appends `i` to `seq[]`.
  - if `k == n` at the end, the state is **safe** and the safe sequence is printed; otherwise (`k < n`), the state is **unsafe** (deadlock possible).

### sample input & output
input (`5` processes, `3` resources):
```text
5 3
0 1 0
2 0 0
3 0 2
2 1 1
0 0 2
7 5 3
3 2 2
9 0 2
2 2 2
4 3 3
3 3 2
```
output:
```text
need:
7 4 3 
1 2 2 
6 0 0 
0 1 1 
4 3 1 
safe sequence: p1 p3 p4 p0 p2
```

### viva points
- does an unsafe state always mean deadlock? no—an unsafe state only means the os cannot guarantee all processes can finish without deadlock if they all request up to their `max`.
- what is the time complexity of the safety algorithm? $O(n^2 \cdot m)$.

---

## 11. fixed partition memory allocation — first fit (`q11_first_fit.c`)

### question
implement memory allocation methods for fixed partition — first fit.

### source code
```c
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
            if (!u[j] && b[j] >= p[i]) { idx = j; break; }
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
```

### compile & run
```sh
gcc q11_first_fit.c -o q11 && ./q11
```

### detailed explanation
- **fixed partition semantics**: memory is pre-divided into `nb` fixed-size partitions `b[0..nb-1]`. each partition can hold **at most one process** (`u[idx] = 1` marks it occupied).
- **first fit strategy**: for each process `i`, scans partitions from index `0` onward and allocates the **first** unoccupied partition (`!u[j]`) large enough to fit (`b[j] >= p[i]`), then `break`s immediately.
- **internal fragmentation**: unused space inside an allocated fixed partition is `b[idx] - p[i]`, summed into `frag`. if no free partition fits, `n/a` is printed.

### sample input & output
input: `5 4`, blocks `100 500 200 300 600`, processes `212 417 112 426`
```text
proc	size	block	frag
1	212	2	288
2	417	5	183
3	112	3	88
4	426	n/a	-
total internal frag: 559
```

### viva points
- why is internal fragmentation produced in fixed partitioning? because a whole partition is dedicated to a single process, leaving `block_size - process_size` unusable by other processes.
- pros/cons of first fit? fastest search (stops at first match), though it can waste large early blocks on small processes.

---

## 12. fixed partition memory allocation — best fit (`q12_best_fit.c`)

### question
implement memory allocation methods for fixed partition — best fit.

### source code
```c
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
```

### compile & run
```sh
gcc q12_best_fit.c -o q12 && ./q12
```

### detailed explanation
- **best fit strategy**: for each process `i`, scans **all** `nb` partitions and chooses the unoccupied partition (`!u[j]`) with `b[j] >= p[i]` that has the **smallest size `b[j]`** (`b[j] < b[idx]`), minimizing leftover internal fragmentation.
- **comparison with first fit**: on the same input (`blocks: 100 500 200 300 600`, `processes: 212 417 112 426`), first fit leaves process 4 unallocated (`frag = 559`), whereas best fit allocates all 4 processes (`frag = 433`).

### sample input & output
input: `5 4`, blocks `100 500 200 300 600`, processes `212 417 112 426`
```text
proc	size	block	frag
1	212	4	88
2	417	2	83
3	112	3	88
4	426	5	174
total internal frag: 433
```

### viva points
- first fit vs best fit vs worst fit? first fit picks the first block >= size; best fit picks the smallest block >= size (minimizes wasted space per allocation, slower full scan); worst fit picks the largest block >= size (leaves larger leftover holes in variable partitioning).
- internal vs external fragmentation? internal = wasted space *inside* an allocated partition; external = enough total free memory exists across non-contiguous blocks, but no single contiguous block fits the request.
