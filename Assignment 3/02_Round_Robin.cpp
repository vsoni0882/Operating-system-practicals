#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, tq;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter time quantum: ";
    cin >> tq;

    vector<int> at(n), bt(n), rt(n), ct(n), tat(n), wt(n);
    for (int i = 0; i < n; i++) {
        cout << "AT BT for P" << i + 1 << ": ";
        cin >> at[i] >> bt[i];
        rt[i] = bt[i];
    }

    int time = 0, completed = 0;
    while (completed < n) {
        bool done = true;
        for (int i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] > 0) {
                done = false;
                if (rt[i] > tq) {
                    time += tq;
                    rt[i] -= tq;
                } else {
                    time += rt[i];
                    ct[i] = time;
                    tat[i] = ct[i] - at[i];
                    wt[i] = tat[i] - bt[i];
                    rt[i] = 0;
                    completed++;
                }
            }
        }
        if (done) time++;
    }

    cout << "P\tAT\tBT\tCT\tTAT\tWT\n";
    for (int i = 0; i < n; i++)
        cout << "P" << i + 1 << "\t" << at[i] << "\t" << bt[i] << "\t" << ct[i]
             << "\t" << tat[i] << "\t" << wt[i] << endl;
}
