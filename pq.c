#include <stdio.h>
#include <limits.h>

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;
    int waiting;
    int turnaround;
    int finish;
    int done;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time, Burst Time and Priority for P%d: ", p[i].pid);
        scanf("%d %d %d", &p[i].arrival, &p[i].burst, &p[i].priority);
        p[i].waiting = 0;
        p[i].turnaround = 0;
        p[i].finish = 0;
        p[i].done = 0;
    }

    int completed = 0, time = 0;

    while (completed < n) {
        int idx = -1;
        int best_priority = INT_MAX;

        // Pick process with highest priority that has arrived
        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].arrival <= time) {
                if (p[i].priority < best_priority) {  // lower = higher priority
                    best_priority = p[i].priority;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            time++;  // no process available → idle CPU
            continue;
        }

        // Run the selected process till completion
        time += p[idx].burst;
        p[idx].finish = time;
        p[idx].turnaround = p[idx].finish - p[idx].arrival;
        p[idx].waiting = p[idx].turnaround - p[idx].burst;
        if (p[idx].waiting < 0) p[idx].waiting = 0;

        p[idx].done = 1;
        completed++;
    }

    // Print results
    float totalWT = 0, totalTAT = 0;
    printf("\nPID\tAT\tBT\tPR\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].priority,
               p[i].waiting, p[i].turnaround);
        totalWT += p[i].waiting;
        totalTAT += p[i].turnaround;
    }

    printf("\nAverage Waiting Time = %.2f", totalWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", totalTAT / n);

    return 0;
}
