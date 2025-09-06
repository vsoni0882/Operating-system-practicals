# Assignment No. 2

Process control system calls: The demonstration of FORK, EXECVE and WAITsystem calls along
with zombie and orphan states.

A. Implement the C program in which main program accepts the integers to be sorted. Main program
uses the FORK system call to create a new process called a child process. Parent process sorts the
integers using sorting algorithm and waits for child process using WAIT system call to sort the integers using any sorting algorithm. Also demonstrate zombie and orphan states.

B. Implement the C program in which main program accepts an array. Main program uses the FORK
system call to create a new process called a child process. Parent process sorts an array and passes the sorted array to child process through the command line arguments of EXECVE system call. The child process uses EXECVE system call to load new program which display array in reverse order.

### Fork()

In Linux, fork() is a system call that is used to create a new process.
It makes a copy of the current process. So after fork(), you have:
    Parent process (the original one)
    Child process (the new one, almost a clone)

They both continue running the code from the same point — but you can tell who's who using the return value of fork():
| `fork()` Return Value | Process                      |
| --------------------- | ---------------------------- |
| `> 0`                 | Parent (it gets child’s PID) |
| `0`                   | Child                        |
| `< 0`                 | Fork failed                  |

All the statements after the fork() are executed twice: 
    Once by the parent process.
    The second time the statements are executed by the child process.

On the success of a fork() system call:
    The Process ID (PID) of the child process is returned to the parent process.
    0 is returned to the child process.

best example of fort() is copying file from one location to another location,
it is done by fork as main program will be doing copying of file and 
child program will display the loading animation until the copying completes;

for more than one fork(), number of process created is 2^n , where n is no of fork()

