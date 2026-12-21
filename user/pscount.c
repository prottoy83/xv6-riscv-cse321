#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int count;

  if (argc != 1) {
    printf("Usage: pscount\n");
    exit(1);
  }

  count = pscount();
  printf("Total allocated processes: %d\n", count);

  exit(0);
}
