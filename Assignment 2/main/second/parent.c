#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void sort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) {
                int t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter elements: ");
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    sort(arr, n);

    char *args[n + 2];
    args[0] = "./child";
    for (int i = 0; i < n; i++) {
        char *buf = malloc(10);
        sprintf(buf, "%d", arr[i]);
        args[i + 1] = buf;
    }
    args[n + 1] = NULL;

    if (fork() == 0) execve("./child", args, NULL);
    else wait(NULL);

    return 0;
}
