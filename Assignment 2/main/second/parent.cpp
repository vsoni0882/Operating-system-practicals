#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>
using namespace std;

void sortArray(vector<int> &arr) {
    for (int i = 0; i < arr.size() - 1; i++)
        for (int j = 0; j < arr.size() - i - 1; j++)
            if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);
    cout << "Enter elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    sortArray(arr);

    char *args[n + 2];
    args[0] = (char *)"./child";
    for (int i = 0; i < n; i++) {
        char *buf = new char[10];
        sprintf(buf, "%d", arr[i]);
        args[i + 1] = buf;
    }
    args[n + 1] = NULL;

    if (fork() == 0) execve("./child", args, NULL);
    else wait(NULL);

    return 0;
}
