#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main ()
{
  int n = 3, child_pid; 
  for (int i = 0; i < n; ++i) {
    child_pid = fork();
    if (child_pid == 0) { sleep(10); }
  }

  exit(0);
}
