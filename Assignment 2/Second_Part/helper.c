#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>

// argument count and argument vector
// argc → Number of command line arguments.
//   argv → Array of strings(char pointers) where each element is a command - line argument.
int main(int argc, char *argv[])
{
  if (argc < 2)
  {
    printf("No numbers provided.\n");
    fprintf(stderr, "Usage: %s <number1> <number2> ... <numberN>\n", argv[0]);
    return 1;
  }
  printf("Inside Helper File Name: %s\n", argv[0]);

  printf("Array Recieved: ");

  int n = argc - 1; 
  int arr[n];       

  for (int i = 0; i < n; i++)
  {
    arr[i] = atoi(argv[i + 1]);
    printf("%d", arr[i]);
    printf(" ");
  }
  printf("\n");
  return 0;

}

// #include <stdlib.h>
// #include <unistd.h>
// #include <sys/wait.h>
// #include <stdio.h>

// int main(int argc, char *argv[])
// {
//   if (argc < 2)
//   {
//     // Check if at least one number is provided
//     printf("No numbers provided.\n");
//     fprintf(stderr, "Usage: %s <number1> <number2> ... <numberN>\n", argv[0]);
//     return 1;
//   }

//   printf("Recieved sorted Array My job is to print the arry in reverse order\n");

//   for(int i = argc - 1; i > 0; i--)
//   {
//     // Print the numbers in reverse order
//     printf("%s ", argv[i]);
//   }

//   printf("\n");
//   return 0;
// }