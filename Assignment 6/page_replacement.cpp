#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findOptimal(vector<int>& pages, int n, vector<int>& frame, int fn, int index) {
    int farthest = index, pos = -1;
    for (int i = 0; i < fn; i++) {
        int j;
        for (j = index; j < n; j++) {
            if (frame[i] == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    pos = i;
                }
                break;
            }
        }
        if (j == n) return i;
    }
    return (pos == -1) ? 0 : pos;
}

int findLRU(vector<int>& time, int fn) {
    int min = time[0], pos = 0;
    for (int i = 1; i < fn; i++) {
        if (time[i] < min) {
            min = time[i];
            pos = i;
        }
    }
    return pos;
}

void fcfs(vector<int>& pages, int n, int fn) {
    vector<int> frame(fn, -1);
    int index = 0, faults = 0;
    for (int i = 0; i < n; i++) {
        if (find(frame.begin(), frame.end(), pages[i]) == frame.end()) {
            frame[index] = pages[i];
            index = (index + 1) % fn;
            faults++;
        }
    }
    cout << "FCFS Page Faults = " << faults << endl;
}

void lru(vector<int>& pages, int n, int fn) {
    vector<int> frame(fn, -1), time(fn, 0);
    int counter = 0, faults = 0;
    for (int i = 0; i < n; i++) {
        auto it = find(frame.begin(), frame.end(), pages[i]);
        if (it != frame.end()) {
            time[it - frame.begin()] = ++counter;
        } else {
            int pos = -1;
            for (int j = 0; j < fn; j++)
                if (frame[j] == -1) { pos = j; break; }
            if (pos == -1) pos = findLRU(time, fn);
            frame[pos] = pages[i];
            time[pos] = ++counter;
            faults++;
        }
    }
    cout << "LRU Page Faults = " << faults << endl;
}

void optimal(vector<int>& pages, int n, int fn) {
    vector<int> frame(fn, -1);
    int faults = 0;
    for (int i = 0; i < n; i++) {
        if (find(frame.begin(), frame.end(), pages[i]) == frame.end()) {
            int pos = -1;
            for (int j = 0; j < fn; j++)
                if (frame[j] == -1) { pos = j; break; }
            if (pos == -1) pos = findOptimal(pages, n, frame, fn, i + 1);
            frame[pos] = pages[i];
            faults++;
        }
    }
    cout << "Optimal Page Faults = " << faults << endl;
}

int main() {
    int n, fn;
    cout << "Enter number of pages: ";
    cin >> n;
    vector<int> pages(n);
    cout << "Enter reference string: ";
    for (int i = 0; i < n; i++) cin >> pages[i];
    cout << "Enter number of frames: ";
    cin >> fn;

    fcfs(pages, n, fn);
    lru(pages, n, fn);
    optimal(pages, n, fn);
    return 0;
}
