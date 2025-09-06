//* 🔹 Assignment 5 – Banker’s Algorithm
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n, m;
    cout << "Enter number of processes: ";
    cin >> n;
    cout << "Enter number of resources: ";
    cin >> m;

    vector<vector<int>> alloc(n, vector<int>(m));
    vector<vector<int>> max(n, vector<int>(m));
    vector<int> avail(m), needRow(m);

    cout << "Enter Allocation Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> alloc[i][j];

    cout << "Enter Maximum Matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> max[i][j];

    cout << "Enter Available Resources:\n";
    for (int j = 0; j < m; j++) cin >> avail[j];

    vector<vector<int>> need(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];

    vector<int> f(n, 0), ans(n);
    int idx = 0;

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (!f[i]) {
                bool flag = true;
                for (int j = 0; j < m; j++) {
                    if (need[i][j] > avail[j]) {
                        flag = false;
                        break;
                    }
                }
                if (flag) {
                    for (int y = 0; y < m; y++)
                        avail[y] += alloc[i][y];
                    ans[idx++] = i;
                    f[i] = 1;
                }
            }
        }
    }

    bool safe = true;
    for (int i = 0; i < n; i++)
        if (!f[i]) safe = false;

    if (safe) {
        cout << "Safe Sequence: ";
        for (int i = 0; i < n; i++) cout << "P" << ans[i] << " ";
        cout << endl;
    } else {
        cout << "System is not in safe state" << endl;
    }
    return 0;
}
