#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int main()
{
  int n;
  printf("Enter Size of Arr: ");
  scanf("%d", &n);

  int arr[n];
  printf("Enter Elements: ");
  for (int i = 0; i < n; i++)
  {
    scanf("%d", &arr[i]);
  }

  // Prepare arguments for execv()
  char *args[n + 2]; // "./second" + n numbers + NULL

  args[0] = "./second"; // The program to execute

  for (int i = 0; i < n; i++)
  {

    args[i + 1] = malloc(12); // Allocate space for an integer (up to 11 digits + '\0')
    if (args[i + 1] == NULL)
    {
      perror("malloc failed");
      exit(1);
    }
    sprintf(args[i + 1], "%d", arr[i]); // Convert int to string
  }

  args[n + 1] = NULL; // execv() requires NULL termination

  // Execute the second program
  execv(args[0], args);

  // If execv fails:
  perror("execv failed");
  return 1;
}

// #include <stdlib.h>
// #include <unistd.h>
// #include <sys/wait.h>
// #include <stdio.h>

// int main() {

//   int n;
//   printf("Enter Size of Arr : ");
//   scanf("%d", &n);

//   int arr[n];
//   printf("Enter Elements : ");
//   for (int i = 0; i < n; i++) {
//     scanf("%d", &arr[i]);
//   }

//   // passing to another file

//   char* args[n + 2];

//   args[0] = "./second";

//   for(int i = 0; i < n; i++) {
//     args[i + 1] = malloc(10); // Allocate memory for each number
//     sprintf(args[i + 1], "%d", arr[i]); // Convert integer to string
//   }

//   args[n + 1] = NULL; // NULL-terminate the array of arguments

//   execv("./second", args); // Execute the second program with the sorted array as arguments
//   printf("Error executing second program\n");

// }