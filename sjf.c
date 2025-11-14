#include <stdio.h>
#include<limits.h>
int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    int pid[n], arrival[n], burst[n], rem[n], waiting[n], tat[n];
    int completed = 0, time = 0, prev = -1;
    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", pid[i]);
        scanf("%d %d", &arrival[i], &burst[i]);
        rem[i] = burst[i];
        waiting[i] = 0;
        tat[i] = 0;
    }
    while (completed < n) {
        int idx = -1;
        int min_rem = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (arrival[i] <= time && rem[i] > 0 && rem[i] < min_rem) {
                min_rem = rem[i];
                idx = i;
            }
        }
        if (idx != -1) {
            rem[idx]--; time++;
            if (rem[idx] == 0) {
                completed++;
                tat[idx] = time - arrival[idx];
                waiting[idx] = tat[idx] - burst[idx];
           }
        } else {
            time++;
        }
    }


    printf("\nPID\tAT\tBT\tWT\tTAT\n");
    float avgWT = 0, avgTAT = 0;
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", pid[i], arrival[i], burst[i], waiting[i], tat[i]);
        avgWT += waiting[i];
        avgTAT += tat[i];
    }

    printf("\nAverage Waiting Time = %.2f", avgWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT / n);

    return 0;
}


/*#include <stdio.h>
#include <limits.h>

struct Process {
    int pid;
    int arrival;
    int service;
    int waiting;
    int turnaround;
    int remaining;
    int finish;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    // Input process details
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter arrival time for process %d: ", p[i].pid);
        scanf("%d", &p[i].arrival);
        printf("Enter service time for process %d: ", p[i].pid);
        scanf("%d", &p[i].service);

        p[i].remaining = p[i].service;
        p[i].waiting = 0;
        p[i].turnaround = 0;
        p[i].finish = 0;
    }

    int completed = 0, current_time = 0;
    int prev = -1;

    while (completed < n) {
        int idx = -1;
        int min_remaining = INT_MAX;

        // Find process with smallest remaining time that has arrived
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= current_time && p[i].remaining > 0) {
                if (p[i].remaining < min_remaining) {
                    min_remaining = p[i].remaining;
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            // No process available, CPU idle
            current_time++;
            continue;
        }

        // Run process for 1 unit of time
        p[idx].remaining--;
        current_time++;

        // If process finished
        if (p[idx].remaining == 0) {
            completed++;
            p[idx].finish = current_time;
            p[idx].turnaround = p[idx].finish - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].service;
            if (p[idx].waiting < 0) p[idx].waiting = 0;
        }
    }

    // Display results
    float total_wait = 0, total_turnaround = 0;
    printf("\nPID\tArrival\tService\tWaiting\tTurnaround\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].service,
               p[i].waiting, p[i].turnaround);
        total_wait += p[i].waiting;
        total_turnaround += p[i].turnaround;
    }

    printf("Average Waiting Time = %.2f\n", total_wait / n);
    printf("Average Turnaround Time = %.2f\n", total_turnaround / n);

    return 0;
}
*/