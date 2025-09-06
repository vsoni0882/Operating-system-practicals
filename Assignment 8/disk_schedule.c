#include <stdio.h>
#include <stdlib.h>

void sstf(int arr[], int n, int head) {
    int done[n], total = 0;
    for (int i = 0; i < n; i++) done[i] = 0;
    for (int i = 0; i < n; i++) {
        int min = 1e9, pos = -1;
        for (int j = 0; j < n; j++) {
            if (!done[j]) {
                int dist = abs(arr[j] - head);
                if (dist < min) { min = dist; pos = j; }
            }
        }
        total += abs(arr[pos] - head);
        head = arr[pos];
        done[pos] = 1;
    }
    printf("SSTF Total Head Movement = %d\n", total);
}

void scan(int arr[], int n, int head, int disk_size) {
    int total = 0;
    int left[n], right[n], l = 0, r = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] < head) left[l++] = arr[i];
        else right[r++] = arr[i];
    }
    left[l++] = 0; 
    right[r++] = disk_size - 1;
    for (int i = 0; i < l-1; i++)
        for (int j = i+1; j < l; j++)
            if (left[i] > left[j]) { int t=left[i]; left[i]=left[j]; left[j]=t; }
    for (int i = 0; i < r-1; i++)
        for (int j = i+1; j < r; j++)
            if (right[i] > right[j]) { int t=right[i]; right[i]=right[j]; right[j]=t; }

    for (int i = 0; i < r; i++) {
        total += abs(head - right[i]);
        head = right[i];
    }
    for (int i = l-1; i >= 0; i--) {
        total += abs(head - left[i]);
        head = left[i];
    }
    printf("SCAN Total Head Movement = %d\n", total);
}

void clook(int arr[], int n, int head) {
    int total = 0;
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (arr[i] > arr[j]) { int t=arr[i]; arr[i]=arr[j]; arr[j]=t; }
    int pos=0;
    for (int i = 0; i < n; i++) if (head < arr[i]) { pos=i; break; }
    for (int i = pos; i < n; i++) {
        total += abs(arr[i]-head);
        head = arr[i];
    }
    for (int i = 0; i < pos; i++) {
        total += abs(arr[i]-head);
        head = arr[i];
    }
    printf("C-LOOK Total Head Movement = %d\n", total);
}

int main() {
    int n, head, disk_size;
    printf("Enter number of requests: ");
    scanf("%d",&n);
    int arr[n];
    printf("Enter request sequence: ");
    for (int i=0;i<n;i++) scanf("%d",&arr[i]);
    printf("Enter initial head: ");
    scanf("%d",&head);
    printf("Enter disk size: ");
    scanf("%d",&disk_size);

    sstf(arr,n,head);
    scan(arr,n,head,disk_size);
    clook(arr,n,head);
    return 0;
}
