#include <bits/stdc++.h>
using namespace std;

void sstf(vector<int> arr, int head) {
    vector<int> done(arr.size(),0);
    int total=0;
    for(int i=0;i<arr.size();i++){
        int pos=-1,minn=INT_MAX;
        for(int j=0;j<arr.size();j++){
            if(!done[j] && abs(arr[j]-head)<minn){
                minn=abs(arr[j]-head);
                pos=j;
            }
        }
        total+=abs(arr[pos]-head);
        head=arr[pos];
        done[pos]=1;
    }
    cout<<"SSTF Total Head Movement = "<<total<<"\n";
}

void scan(vector<int> arr,int head,int disk_size){
    vector<int> left,right;
    for(int x:arr){
        if(x<head) left.push_back(x);
        else right.push_back(x);
    }
    left.push_back(0);
    right.push_back(disk_size-1);
    sort(left.begin(),left.end());
    sort(right.begin(),right.end());
    int total=0;
    for(int x:right){ total+=abs(head-x); head=x; }
    for(int i=left.size()-1;i>=0;i--){ total+=abs(head-left[i]); head=left[i]; }
    cout<<"SCAN Total Head Movement = "<<total<<"\n";
}

void clook(vector<int> arr,int head){
    sort(arr.begin(),arr.end());
    int pos=0;
    for(int i=0;i<arr.size();i++) if(head<arr[i]){ pos=i; break; }
    int total=0;
    for(int i=pos;i<arr.size();i++){ total+=abs(arr[i]-head); head=arr[i]; }
    for(int i=0;i<pos;i++){ total+=abs(arr[i]-head); head=arr[i]; }
    cout<<"C-LOOK Total Head Movement = "<<total<<"\n";
}

int main(){
    int n,head,disk_size;
    cout<<"Enter number of requests: ";
    cin>>n;
    vector<int> arr(n);
    cout<<"Enter request sequence: ";
    for(int i=0;i<n;i++) cin>>arr[i];
    cout<<"Enter initial head: ";
    cin>>head;
    cout<<"Enter disk size: ";
    cin>>disk_size;
    sstf(arr,head);
    scan(arr,head,disk_size);
    clook(arr,head);
}
