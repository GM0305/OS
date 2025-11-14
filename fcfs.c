#include <stdio.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int arrivalTime[n], serviceTime[n], pid[n];
    int waitingTime[n], finishTime[n], turnAt[n];

    // Process IDs
    for (int i = 0; i < n; i++) {
        pid[i] = i + 1;
    }

    // Input burst (service) time
    for (int i = 0; i < n; i++) {
        printf("Service Time for Process %d: ", pid[i]);
        scanf("%d", &serviceTime[i]);
    }

    // Input arrival time
    for (int i = 0; i < n; i++) {
        printf("Arrival Time for Process %d: ", pid[i]);
        scanf("%d", &arrivalTime[i]);
    }

    // ------------------ SORT BY ARRIVAL TIME ------------------
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arrivalTime[j] > arrivalTime[j + 1]) {
                // swap arrival time
                int temp = arrivalTime[j];
                arrivalTime[j] = arrivalTime[j + 1];
                arrivalTime[j + 1] = temp;

                // swap service time
                temp = serviceTime[j];
                serviceTime[j] = serviceTime[j + 1];
                serviceTime[j + 1] = temp;

                // swap process ID
                temp = pid[j];
                pid[j] = pid[j + 1];
                pid[j + 1] = temp;
            }
        }
    }

    // ------------------ CALCULATE TIMES ------------------
    finishTime[0] = arrivalTime[0] + serviceTime[0];
    waitingTime[0] = 0;
    turnAt[0] = serviceTime[0];

    for (int i = 1; i < n; i++) {
        if (arrivalTime[i] > finishTime[i - 1]) {
            // CPU idle time
            finishTime[i] = arrivalTime[i] + serviceTime[i];
            waitingTime[i] = 0;
        } else {
            finishTime[i] = finishTime[i - 1] + serviceTime[i];
            waitingTime[i] = finishTime[i - 1] - arrivalTime[i];
        }
        turnAt[i] = waitingTime[i] + serviceTime[i];
    }

    // ------------------ DISPLAY ------------------
    float totalWT = 0, totalTAT = 0;
    printf("\npid\tArrival\tService\tWaiting\tTurnAround\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n",
               pid[i], arrivalTime[i], serviceTime[i],
               waitingTime[i], turnAt[i]);
        totalWT += waitingTime[i];
        totalTAT += turnAt[i];
    }

    printf("\nAverage Waiting Time: %.2f", totalWT / n);
    printf("\nAverage Turnaround Time: %.2f\n", totalTAT / n);

    return 0;
}
