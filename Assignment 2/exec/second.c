

#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>

int main(int argc, char *argv[]) // argument count and argument vector

// argc → Number of command line arguments.

//   argv → Array of strings(char pointers) where each element is a command - line argument.
{

  

  if (argc < 2)
  {
    // Check if at least one number is provided
    printf("No numbers provided.\n");
    fprintf(stderr, "Usage: %s <number1> <number2> ... <numberN>\n", argv[0]);
    return 1;
  }
  printf("%s", argv[0]);

  printf("Array Recieved: ");

  int n = argc - 1; // Number of elements passed
  int arr[n];       // Array to hold the integers

  for (int i = 0; i < n; i++)
  {
    arr[i] = atoi(argv[i + 1]);
    printf("%d", arr[i]);
  }
  printf("\n");
  return 0;

  // Process the received array as needed
  // For example, you can print the elements or perform calculations
}