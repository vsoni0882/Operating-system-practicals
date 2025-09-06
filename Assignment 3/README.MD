Assignment No. 3:
Implement the C program for CPU Scheduling Algorithms: Shortest Job First
(Preemptive) and Round Robin with different arrival time.


Terminologies Used in CPU Scheduling
Arrival Time: The time at which the process arrives in the ready queue.
Completion Time: The time at which the process completes its execution.
Burst Time: Time required by a process for CPU execution.
Turn Around Time: Time Difference between completion time and arrival time.

Turn Around Time = Completion Time  –  Arrival Time

Waiting Time(W.T): Time Difference between turn around time and burst time.
Waiting Time = Turn Around Time  –  Burst Time


| **Parameter**       | **Symbol** | **Formula**                                    | **Explanation**                                                            |
| ------------------- | ---------- | ---------------------------------------------- | -------------------------------------------------------------------------- |
| **Arrival Time**    | `AT[i]`    | —                                              | Time at which process `i` enters the ready queue.                          |
| **Burst Time**      | `BT[i]`    | —                                              | Total time required by process `i` for execution.                          |
| **Completion Time** | `CT[i]`    | `CT[i] = time when process finishes execution` | Time at which process `i` finishes execution.                              |
| **Turnaround Time** | `TAT[i]`   | `TAT[i] = CT[i] - AT[i]`                       | Total time taken from arrival to completion.                               |
| **Waiting Time**    | `WT[i]`    | `WT[i] = TAT[i] - BT[i]`                       | Time process `i` spent waiting in the ready queue.                         |
|                     |            | or `WT[i] = CT[i] - AT[i] - BT[i]`             | Alternate formula if CT is known.                                          |
| **Response Time**   | `RT[i]`    | `RT[i] = start_time[i] - AT[i]`                | Time from arrival to the first CPU allocation. (for preemptive scheduling) |
| **Idle Time**       | —          | `Idle = start_time[i] - CT[i-1]` (if any)      | Time when CPU is idle between two process executions.                      |
| **Start Time**      | —          | `start_time[i] = max(current time, AT[i])`     | When a process actually starts execution.                                  |
