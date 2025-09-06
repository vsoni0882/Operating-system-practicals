/**
 * * SJF -> SJF picks the process with the smallest burst time next.
 * * SJF -> this is example is -> non-preemtive -> completion of process without any interaption

 */
#include <bits/stdc++.h>
using namespace std;

struct Process {
  int id;
  int arrivalTime;
  int burstTime;
  int waitingTime;
  int turnaroundTime;
  int completionTime;
};

// Sort by Arrival Time, and then by Burst Time (for same arrival)
bool compareArrival(const Process &a, const Process &b) {
  if (a.arrivalTime == b.arrivalTime)
    return a.burstTime < b.burstTime;
  return a.arrivalTime < b.arrivalTime;
}

// Find next process with min burstTime from arrived ones
int findNextProcess(const vector<Process> &proc, vector<bool> &done, int currentTime) {
  int idx = -1;
  int minBurst = INT_MAX;

  for (int i = 0; i < proc.size(); i++) {
    if (done[i] == false && proc[i].arrivalTime <= currentTime) {
      if (proc[i].burstTime < minBurst) {
        minBurst = proc[i].burstTime;
        idx = i;
      }
    }
  }
  return idx;
}

int main() {
  int n;
  cout << "Enter number of processes: ";
  cin >> n;

  vector<Process> proc(n);

  for (int i = 0; i < n; ++i) {
    cout << "Enter arrival and burst time for Process " << i + 1 << ": ";
    cin >> proc[i].arrivalTime >> proc[i].burstTime;
    proc[i].id = i + 1;
  }

  sort(proc.begin(), proc.end(), compareArrival);  // Optional for better start

  vector<bool> done(n, false);
  int completed = 0, currentTime = 0;
  float totalWT = 0, totalTAT = 0;

  while (completed < n) {
    int idx = findNextProcess(proc, done, currentTime);// find next process haivng 
    if (idx == -1) {
      currentTime++;
      continue;
    }

    proc[idx].waitingTime = currentTime - proc[idx].arrivalTime;

    currentTime += proc[idx].burstTime;

    proc[idx].completionTime = currentTime;

    proc[idx].turnaroundTime = proc[idx].completionTime - proc[idx].arrivalTime;

    totalWT += proc[idx].waitingTime;
    totalTAT += proc[idx].turnaroundTime;
    done[idx] = true;
    completed++;
  }

  cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";
  for (auto &p : proc) {
    cout << "P" << p.id << "\t" << p.arrivalTime << "\t" << p.burstTime << "\t"
         << p.completionTime << "\t" << p.turnaroundTime << "\t" << p.waitingTime << "\n";
  }

  cout << "\nAverage Waiting Time = " << totalWT / n;
  cout << "\nAverage Turnaround Time = " << totalTAT / n << endl;

  return 0;
}
