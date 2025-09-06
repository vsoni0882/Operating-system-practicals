#include <stdio.h>

int findOptimal(int pages[], int n, int frame[], int fn, int index) {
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

int findLRU(int time[], int fn) {
    int min = time[0], pos = 0;
    for (int i = 1; i < fn; i++) {
        if (time[i] < min) {
            min = time[i];
            pos = i;
        }
    }
    return pos;
}

void fcfs(int pages[], int n, int fn) {
    int frame[fn], index = 0, faults = 0;
    for (int i = 0; i < fn; i++) frame[i] = -1;
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < fn; j++)
            if (frame[j] == pages[i]) found = 1;
        if (!found) {
            frame[index] = pages[i];
            index = (index + 1) % fn;
            faults++;
        }
    }
    printf("FCFS Page Faults = %d\n", faults);
}

void lru(int pages[], int n, int fn) {
    int frame[fn], time[fn], counter = 0, faults = 0;
    for (int i = 0; i < fn; i++) frame[i] = -1;
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < fn; j++) {
            if (frame[j] == pages[i]) {
                found = 1;
                time[j] = ++counter;
            }
        }
        if (!found) {
            int pos = -1;
            for (int j = 0; j < fn; j++)
                if (frame[j] == -1) { pos = j; break; }
            if (pos == -1) pos = findLRU(time, fn);
            frame[pos] = pages[i];
            time[pos] = ++counter;
            faults++;
        }
    }
    printf("LRU Page Faults = %d\n", faults);
}

void optimal(int pages[], int n, int fn) {
    int frame[fn], faults = 0;
    for (int i = 0; i < fn; i++) frame[i] = -1;
    for (int i = 0; i < n; i++) {
        int found = 0;
        for (int j = 0; j < fn; j++)
            if (frame[j] == pages[i]) found = 1;
        if (!found) {
            int pos = -1;
            for (int j = 0; j < fn; j++)
                if (frame[j] == -1) { pos = j; break; }
            if (pos == -1) pos = findOptimal(pages, n, frame, fn, i + 1);
            frame[pos] = pages[i];
            faults++;
        }
    }
    printf("Optimal Page Faults = %d\n", faults);
}

int main() {
    int n, fn;
    printf("Enter number of pages: ");
    scanf("%d", &n);
    int pages[n];
    printf("Enter reference string: ");
    for (int i = 0; i < n; i++) scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &fn);

    fcfs(pages, n, fn);
    lru(pages, n, fn);
    optimal(pages, n, fn);
    return 0;
}
