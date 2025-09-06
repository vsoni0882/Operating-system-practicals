#include <bits/stdc++.h>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main()
{
  int n;
  cout << "Enter Size of Arr : ";
  cin >> n;

  vector<int> nums(n);
  cout << "Enter Elements : ";
  for (int i = 0; i < n; i++)
  {
    cin >> nums[i];
  }

  pid_t pid = fork();

  if (pid < 0)
  {
    cerr << "Fork Failed" << endl;
    exit(1);
  }

  else if (pid == 0)
  {
    //! Child Process
    sleep(3); // Delay to show orphan if parent exits early
    cout << "\n[Child] PID: " << getpid() << ", Parent PID: " << getppid() << endl;

    sort(nums.begin(), nums.end()); // Sorting
    cout << "[Child] Sorted Vector: ";
    for (int i : nums)
      cout << i << " ";
    cout << "\n[Child] Finished\n"
         << endl;
  }
  else
  {
    //! Parent Process
    wait(NULL); // Wait for child to avoid zombie
    cout << "\n[Parent] PID: " << getpid() << ", Child PID: " << pid << endl;

    sort(nums.begin(), nums.end()); // Sorting
    cout << "[Parent] Sorted Vector: ";
    for (int i : nums)
      cout << i << " ";
    cout << "\n[Parent] Finished\n"
         << endl;
  }

  return 0;
}
