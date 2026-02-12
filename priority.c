#include <stdio.h>

int main() {
    int n, i;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int pid[n], at[n], bt[n], pr[n];
    int wt[n], tat[n], ct[n];
    int completed[n];

    // Initialize process IDs and completion status
    for (i = 0; i < n; i++) {
        pid[i] = i + 1;
        completed[i] = 0;
    }

    // Input process details
    for (i = 0; i < n; i++) {
        printf("\nProcess P%d\n", pid[i]);
        printf("Enter Arrival Time: ");
        scanf("%d", &at[i]);
        printf("Enter Burst Time: ");
        scanf("%d", &bt[i]);
        printf("Enter Priority (smaller number = higher priority): ");
        scanf("%d", &pr[i]);
    }

    int time = 0;
    int count = 0;
    float total_wt = 0, total_tat = 0;

    while (count < n) {
        int idx = -1;

        // Find process with highest priority among arrived processes
        for (i = 0; i < n; i++) {
            if (completed[i] == 0 && at[i] <= time) {
                if (idx == -1) {
                    idx = i; // first eligible process
                } else if (pr[i] < pr[idx]) {
                    idx = i; // higher priority
                } else if (pr[i] == pr[idx]) { 
                    // tie-breaking
                    if (at[i] < at[idx])
                        idx = i;
                    else if (at[i] == at[idx] && pid[i] < pid[idx])
                        idx = i;
                }
            }
        }

        if (idx == -1) {
            time++; // no process has arrived yet
        } else {
            time += bt[idx];
            ct[idx] = time;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];

            total_wt += wt[idx];
            total_tat += tat[idx];

            completed[idx] = 1;
            count++;
        }
    }

    // Print result table
    printf("\nPID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               pid[i], at[i], bt[i], pr[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage Waiting Time = %.2f", total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);

    return 0;
}
