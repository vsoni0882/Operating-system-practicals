#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

void sortArray(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
}

void display(int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    pid_t pid = fork();

    if (pid == 0) {
        sortArray(arr, n);
        cout << "Child sorted array: ";
        display(arr, n);
        sleep(5);
    } else {
        wait(NULL);
        sortArray(arr, n);
        cout << "Parent sorted array: ";
        display(arr, n);
    }
    return 0;
}
