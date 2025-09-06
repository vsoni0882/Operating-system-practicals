#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<int> at(n), bt(n), rt(n), ct(n), tat(n), wt(n), finish(n, 0);
    for (int i = 0; i < n; i++) {
        cout << "AT BT for P" << i + 1 << ": ";
        cin >> at[i] >> bt[i];
        rt[i] = bt[i];
    }

    int completed = 0, time = 0;
    while (completed < n) {
        int idx = -1, mn = INT_MAX;
        for (int i = 0; i < n; i++)
            if (at[i] <= time && !finish[i] && rt[i] < mn) {
                mn = rt[i];
                idx = i;
            }
        if (idx == -1) { time++; continue; }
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

    cout << "P\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
        cout << "P" << i + 1 << "\t" << at[i] << "\t" << bt[i] << "\t" << ct[i]
             << "\t" << tat[i] << "\t" << wt[i] << endl;
}
