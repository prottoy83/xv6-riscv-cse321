#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int i;
  int state = 0;
  int count;

  if (argc != 2) {
    printf("Usage: psfilter <state>\n");
    printf("1 - USED\n");
    printf("2 - SLEEPING\n");
    printf("3 - RUNNABLE\n");
    printf("4 - RUNNING\n");
    printf("5 - ZOMBIE\n");
    exit(1);
  }

  for (i = 0; argv[1][i] != '\0'; i++) {
    if (argv[1][i] < '0' || argv[1][i] > '9') {
      printf("Error: Invalid process state.\n");
      exit(1);
    }

    state = state * 10 + (argv[1][i] - '0');

    if (state > 5) {
      printf("Error: Invalid process state.\n");
      exit(1);
    }
  }

  if (state < 1) {
    printf("Error: Invalid process state.\n");
    exit(1);
  }

  count = psfilter(state);

  if (count < 0) {
    printf("Error: Invalid process state.\n");
    exit(1);
  }

  if (count == 0)
    printf("No matching processes found.\n");

  printf("Total matching processes: %d\n", count);
  exit(0);
}
