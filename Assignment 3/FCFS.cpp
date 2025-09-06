#include <bits/stdc++.h>
using namespace std;

vector<int> findWt(vector<int>& at, vector<int>& bt, int n) {
  vector<int> wt(n, 0);
  int service_time = at[0];  // first process starts at its arrival
  wt[0] = 0;

  for (int i = 1; i < n; i++) {
    service_time += bt[i - 1];
    wt[i] = service_time - at[i];

    if (wt[i] < 0) wt[i] = 0;  
  }

  return wt;
}

// Calculate Completion Time
vector<int> findCt(vector<int>& at, vector<int>& bt, vector<int>& wt, int n) {
  vector<int> ct(n, 0);

  for (int i = 0; i < n; i++) {
    ct[i] = at[i] + wt[i] + bt[i];
  }

  return ct;
}

// Calculate Turnaround Time
vector<int> findTat(vector<int>& at, vector<int>& ct, int n) {
  vector<int> tat(n, 0);

  for (int i = 0; i < n; i++) {
    tat[i] = ct[i] - at[i];
  }

  return tat;
}

int main() {
  vector<int> prc = {1, 2, 3, 4};
  vector<int> at = {0, 1, 2, 3};     // Arrival Time
  vector<int> bt = {12, 43, 3, 18};  // Burst Time
  int n = prc.size();

  vector<int> wt = findWt(at, bt, n);
  vector<int> ct = findCt(at, bt, wt, n);
  vector<int> tat = findTat(at, ct, n);

  cout << "Prc\tAT\tBT\tWT\tCT\tTAT\n";
  for (int i = 0; i < n; i++) {
    cout << "P" << prc[i] << "\t"
         << at[i] << "\t"
         << bt[i] << "\t"
         << wt[i] << "\t"
         << ct[i] << "\t"
         << tat[i] << "\n";
  }

  return 0;
}

// #include <bits/stdc++.h>
// using namespace std;

// vector<int> findWt(vector<int>& prc, int n, vector<int>& bt) {
//   vector<int> wt(n, 0);

//   wt[0] = 0;

//   for (int i = 1; i < n; i++) {
//     wt[i] = bt[i - 1] + wt[i - 1];
//   }

//   return wt;
// }
// vector<int> findTat(vector<int>& prc, int n, vector<int>& bt, vector<int>& wt) {
//   vector<int> tat(n, 0);

//   return tat;
// }
// vector<int> findCt(vector<int>& prc, int n, vector<int>& bt, vector<int>& wt) {
//   vector<int> completion_time(n, 0);

//   for (int i = 0; i < n; i++) {
//     completion_time[i] = bt[i] + wt[i];
//   }

//   return completion_time;
// }

// int main() {
//   vector<int> prc = {1, 2, 3, 4};
//   int size = prc.size();

//   vector<int> bt = {12, 43, 3, 18};

//   vector<int> wt = findWt(prc, size, bt);

//   cout << "Processes Id are : ";
//   for (auto i : prc) cout << i << " ";

//   cout << "\nWaiting time is : ";
//   for (auto i : wt) cout << i << " ";

//   // Completion Time is the exact time when a process finishes execution on the CPU.
//   vector<int> ct = findCt(prc, size, bt, wt);
//   cout << "\nCompletion time of each process : ";
//   for (auto i : ct) cout << i << " ";

//   vector<int>tat = findTat(prc, size, bt, wt);
//   cout << "\nTurn Around Time is : ";
//   for(auto i : tat) cout << i << " ";
// }