#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdlib.h>

/**
 * ! Notes Regarding the code:
 * * 1: why we are using `malloc`?
 *    - We are using `malloc` to dynamically allocate memory for each argument that we pass
 *      to the `execv` function. Since `execv` expects an array of strings (character pointers),
 *     we need to ensure that each string has enough space to hold the integer values converted
 *     to strings.
 * * * 2: Why we are passing the array to execv to child process?
 *   - Only the child process should execv() another program.
 *   - execv() replaces the current process with a new one.
 *   - If the parent process were to call execv(), it would replace itself with the new program,
 *     and the child process would not be able to continue executing.
 * * 3: Why we are using `wait(NULL)` in the parent process?
 *   -  When fork() creates a child, both processes run in parallel.
 *   - If the parent exits early, the child keeps running (called orphan).
 *   - If the parent needs to wait for child, we do:
 *      wait(NULL);  // Wait for any child process to finish
 * * 4 Always remember that if similar code like print statement is used in both parent and child process,
 *    the output may not be in the order you expect because both processes run concurrently.
 *   - The output from the parent process may appear before or after the output from the child process,
 */

void bubbleSort(int arr[], int n)
{
  for (int i = 0; i < n - 1; i++)
  {
    for (int j = 0; j < n - i - 1; j++)
    {
      if (arr[j] > arr[j + 1])
      {
        // Swap arr[j] and arr[j + 1]
        int temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }
}

int main()
{

  int n;
  printf("Enter Size of Arr : ");
  scanf("%d", &n);

  int arr[n];
  printf("Enter Elements : ");
  for (int i = 0; i < n; i++)
  {
    scanf("%d", &arr[i]);
  }

  bubbleSort(arr, n); // Sort the array using bubble sort

  pid_t pid = fork();

  if (pid < 0)
  {
    perror("Fork failed");
    return 1;
  }
  else if (pid == 0)
  { //* Child process

    // printf("Inside Child Process\n");

    //? char *args[] = {"./child", "1", "2", "3", NULL};
    char *args[n + 2];    // +2 for program name and NULL terminator
    args[0] = "./helper"; // Name of the program to execute
    args[n + 1] = NULL;   // NULL-terminate the array of arguments

    for (int i = 0; i < n; i++)
    {
      args[i + 1] = malloc(10);           
      sprintf(args[i + 1], "%d", arr[i]); // Convert integer to string
    }

    // todo: argv only accepts char pointers, so we need to convert integers to strings

    execv("./helper", args); 
    perror("execv failed");  
    exit(1);                 
  }
  else

  { //* Parent process
    // printf("Back to Parent Process\n");
    wait(NULL); // Wait for child process to finish
    printf("Parent Process: PID = %d, Child PID = %d\n", getpid(), pid);
  }
  return 0;
}
