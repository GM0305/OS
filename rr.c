#include <stdio.h>
#include<limits.h>
int main() {
    int n,quantime;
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
    printf("Enter quantum time ");
    scanf("%d", &quantime);
    while (completed < n) {
        int done =1;
        for(int i=0;i<n;i++){
            if(rem[i]>0 &&arrival[i]<=time){
                done =0;
                if(rem[i]>quantime){
                    time+=quantime;
                    rem[i]-=quantime;
                }else{
                    time+=rem[i];
                    waiting[i]=time -burst[i]-arrival[i];
                    tat[i]=waiting[i]+burst[i];
                    rem[i]=0;
                    completed++;
                }
            }
        }
        if(done){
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

struct Process {
    int pid, arrival, burst, remaining, finish, waiting, tat;
};

int main() {
    int n, quantum;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for P%d: ", p[i].pid);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].finish = p[i].waiting = p[i].tat = 0;
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    int time = 0, completed = 0;
    int queue[1000], front = 0, rear = 0;
    int visited[n];
    for (int i = 0; i < n; i++) visited[i] = 0;

    // push first process (smallest arrival)
    int earliest = 0;
    for (int i = 1; i < n; i++) {
        if (p[i].arrival < p[earliest].arrival) earliest = i;
    }
    time = p[earliest].arrival;
    queue[rear++] = earliest;
    visited[earliest] = 1;

    while (completed < n) {
        int idx = queue[front++];
        
        // Run for min(quantum, remaining)
        int exec = (p[idx].remaining > quantum) ? quantum : p[idx].remaining;
        p[idx].remaining -= exec;
        time += exec;

        // Check new arrivals during this time
        for (int i = 0; i < n; i++) {
            if (!visited[i] && p[i].arrival <= time) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }

        // If process still needs time, push back
        if (p[idx].remaining > 0) {
            queue[rear++] = idx;
        } else {
            p[idx].finish = time;
            p[idx].tat = p[idx].finish - p[idx].arrival;
            p[idx].waiting = p[idx].tat - p[idx].burst;
            completed++;
        }

        // If queue empty, jump to next arrival
        if (front == rear && completed < n) {
            int next_arrival = -1;
            for (int i = 0; i < n; i++) {
                if (!visited[i]) {
                    if (next_arrival == -1 || p[i].arrival < p[next_arrival].arrival) {
                        next_arrival = i;
                    }
                }
            }
            time = p[next_arrival].arrival;
            queue[rear++] = next_arrival;
            visited[next_arrival] = 1;
        }
    }

    // Print results
    float avgWT = 0, avgTAT = 0;
    printf("\nPID\tAT\tBT\tWT\tTAT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", p[i].pid, p[i].arrival, p[i].burst,
               p[i].waiting, p[i].tat);
        avgWT += p[i].waiting;
        avgTAT += p[i].tat;
    }

    printf("\nAverage Waiting Time = %.2f", avgWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", avgTAT / n);

    return 0;
}
*/