#include <stdio.h>
#include <stdbool.h>

/*
 * Banker's Algorithm (Deadlock Avoidance)
 * - Reads: number of processes P and resource types R
 * - Input matrices: Allocation[P][R], Max[P][R], Available[R]
 * - Computes Need = Max - Allocation
 * - Runs safety algorithm to determine a safe sequence (if any)
 *
 * Notes:
 * - This implementation uses variable-length arrays (C99). For large/portable systems,
 *   prefer dynamic allocation (malloc/free).
 * - For brevity this code does not perform exhaustive input validation (returns to be
 *   added in production).
 */

int main() {
    int P, R;

    /* Read number of processes and resource types */
    printf("Enter number of processes: ");
    scanf("%d", &P);
    printf("Enter number of resource types: ");
    scanf("%d", &R);

    /* Matrices and vectors:
     * - allocation[i][j]: resources of type j currently allocated to process i
     * - max[i][j]: maximum demand of process i for resource j
     * - available[j]: currently available units of resource j in the system
     * - need[i][j]: remaining resource needed by process i to finish (max - allocation)
     * - finish[i]: boolean marker used by safety algorithm (0 = not finished, 1 = finished)
     * - safeSeq[]: holds the resulting safe sequence of process indices, if any
     * - work[j]: temporary copy of available[] used during safety simulation
     *
     * Using VLAs for clarity; ensure your compiler supports C99 or later.
     */
    int allocation[P][R], max[P][R], available[R], need[P][R];
    int finish[P], safeSeq[P], work[R];

    /* Input Allocation matrix (current allocations) */
    printf("\nEnter Allocation Matrix (P x R):\n");
    for (int i = 0; i < P; i++) {
        printf("P%d: ", i);                   // prompt for process i
        for (int j = 0; j < R; j++) {
            scanf("%d", &allocation[i][j]);  // read allocation[i][j]
        }
    }

    /* Input Max matrix (maximum demand for each process) */
    printf("\nEnter Max Matrix (P x R):\n");
    for (int i = 0; i < P; i++) {
        printf("P%d: ", i);                   // prompt for process i
        for (int j = 0; j < R; j++) {
            scanf("%d", &max[i][j]);         // read max[i][j]
        }
    }

    /* Input Available vector (available instances of each resource type) */
    printf("\nEnter Available Resources (R): ");
    for (int i = 0; i < R; i++) {
        scanf("%d", &available[i]);          // read available[j]
    }

    /* Compute Need matrix: Need = Max - Allocation
     * - If Max < Allocation (invalid input) need becomes negative; practical code should validate this.
     */
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < R; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    /* Print a summary table: Process | Allocation | Max | Need
     * This helps in viva/practical to show the computed matrices.
     */
    printf("\nProcess\tAllocation\tMax\t\tNeed\n");
    for (int i = 0; i < P; i++) {
        printf("P%d\t", i);
        for (int j = 0; j < R; j++) {
            printf("%d ", allocation[i][j]);  // print allocation row
        }
        printf("\t\t");
        for (int j = 0; j < R; j++) {
            printf("%d ", max[i][j]);         // print max row
        }
        printf("\t\t");
        for (int j = 0; j < R; j++) {
            printf("%d ", need[i][j]);        // print need row
        }
        printf("\n");
    }

    /* Initialize work and finish arrays for safety algorithm
     * - work[] starts as a copy of available[] and will be updated as we simulate process completion.
     * - finish[i] = 0 indicates process i has not yet been considered/finished.
     */
    for (int i = 0; i < R; i++) work[i] = available[i];
    for (int i = 0; i < P; i++) finish[i] = 0;

    /* Safety algorithm:
     * - Try to find a process whose Need <= Work for all resource types.
     * - If found, assume the process runs to completion, release its Allocation to Work,
     *   mark it finished, and append it to the safe sequence.
     * - Repeat until either all processes finish (safe) or no progress can be made (unsafe).
     */
    int count = 0;                     // number of processes included in safeSeq
    while (count < P) {
        bool found = false;            // whether we found a process in this pass

        for (int i = 0; i < P; i++) {
            if (finish[i] == 0) {
                      // consider only unfinished processes
                int j;
                /* Check if need[i][*] <= work[*] for all resources */
                for (j = 0; j < R; j++) {
                    if (need[i][j] > work[j])
                        break;          // cannot satisfy process i now
                }
                /* If all resources satisfy need <= work, simulate finishing process i */
                if (j == R) {
                    for (int k = 0; k < R; k++) {
                        work[k] += allocation[i][k];  // release allocated resources
                    }
                    safeSeq[count++] = i; // append process i to safe sequence
                    finish[i] = 1;        // mark finished
                    found = true;         // we made progress in this iteration
                }
            }
        }

        /* If no unfinished process could be satisfied with current work[], the system is unsafe */
        if (!found) {
            printf("\nSystem is NOT in a safe state.\n");
            return 0;
        }
    }

    /* If loop completes, all processes can finish — print safe sequence */
    printf("\nSystem is in a SAFE state.\nSafe sequence: ");
    for (int i = 0; i < P; i++) {
        printf("P%d", safeSeq[i]);
        if (i != P - 1) printf(" -> ");
    }
    printf("\n");

    return 0;
}
