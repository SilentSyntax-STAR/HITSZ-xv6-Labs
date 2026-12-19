#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) {
  // argc:命令行参数的个数
  if (argc != 2) {
    fprintf(2, "usage: sleep ticks\n");
    exit(1);
  }

  int ticks = atoi(argv[1]);
  sleep(ticks);
  printf("Sleep %d\n", ticks);
  exit(0);
  
}