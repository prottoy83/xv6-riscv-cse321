#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int n = 0;
  int created = 0;
  int pid;

  // Check number of arguments
  if(argc != 2){
    fprintf(2, "Usage: pstest <n>\n");
    exit(1);
  }

  // Validate numeric input
  for(int i = 0; argv[1][i] != '\0'; i++){
    if(argv[1][i] < '0' || argv[1][i] > '9'){
      fprintf(2, "Error: Number of children must be between 1 and 5.\n");
      exit(1);
    }

    n = n * 10 + (argv[1][i] - '0');

    if(n > 5){
      fprintf(2, "Error: Number of children must be between 1 and 5.\n");
      exit(1);
    }
  }

  if(n < 1){
    fprintf(2, "Error: Number of children must be between 1 and 5.\n");
    exit(1);
  }

  printf("Creating %d child processes...\n", n);

  // Create all children before waiting
  for(int i = 0; i < n; i++){
    pid = fork();

    if(pid < 0){
      fprintf(2, "Error: fork failed.\n");
      break;
    }

    if(pid == 0){
      printf("Child created. PID: %d\n", getpid());
      sleep(200);
      exit(0);
    }

    created++;
  }

  // Collect all successfully created children
  for(int i = 0; i < created; i++){
    if(wait(0) < 0){
      fprintf(2, "Error: wait failed.\n");
      exit(1);
    }
  }

  if(created != n)
    exit(1);

  printf("All child processes have terminated.\n");
  exit(0);
}
