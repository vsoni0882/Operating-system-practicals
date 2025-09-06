#include <stdio.h>
#include <limits.h>

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], rt[n], ct[n], tat[n], wt[n], finish[n];
    for (int i = 0; i < n; i++) {
        printf("AT BT for P%d: ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        rt[i] = bt[i];
        finish[i] = 0;
    }

    int completed = 0, time = 0;
    while (completed < n) {
        int idx = -1, mn = INT_MAX;
        for (int i = 0; i < n; i++)
            if (at[i] <= time && !finish[i] && rt[i] < mn) {
                mn = rt[i];
                idx = i;
            }
        if (idx == -1) {
            time++;
            continue;
        }
        rt[idx]--;
        if (rt[idx] == 0) {
            finish[idx] = 1;
            completed++;
            ct[idx] = time + 1;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];
        }
        time++;
    }

    printf("P\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
    return 0;
}
