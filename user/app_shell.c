/*
 * This app starts a very simple shell and executes some simple commands.
 * The commands are stored in the hostfs_root/shellrc
 * The shell loads the file and executes the command line by line.                 
 */
#include "user_lib.h"
#include "string.h"
#include "util/types.h"

int main(int argc, char *argv[]){
  char command[256], para[256], cwd[256];
  printu("Welcome to PKE Shell.\n");
  printu("Type 'q' to quit.\n");
  while(1){
    read_cwd(cwd);
    printu("root@shell:%s$", cwd);
    scanu("%s %s", &command, &para);
    if(strcmp("q", command) == 0){
      printu("Shutting down...\nGoodbye.\n");
      break;
    }
    if(strcmp("cd", command) == 0){
      change_cwd(para);
      continue;
    }
    int pid = fork();
    if(pid == 0){
      exec(command, para);
      return 1;
    }
    else{
      wait(pid);
    }
  }
  exit(0);
  return 0;
}

// int main(int argc, char *argv[]) {
//   printu("\n======== Shell Start ========\n\n");
//   int fd;
//   int MAXBUF = 1024;
//   char buf[MAXBUF];
//   char *token;
//   char delim[3] = " \n";
//   fd = open("/shellrc", O_RDONLY);

//   read_u(fd, buf, MAXBUF);
//   close(fd);
//   char *command = naive_malloc();
//   char *para = naive_malloc();
//   int start = 0;
//   while (1)
//   {
//     if(!start) {
//       token = strtok(buf, delim);
//       start = 1;
//     }
//     else 
//       token = strtok(NULL, delim);
//     strcpy(command, token);
//     token = strtok(NULL, delim);
//     strcpy(para, token);
//     if(strcmp(command, "END") == 0 && strcmp(para, "END") == 0)
//       break;
//     printu("Next command: %s %s\n\n", command, para);
//     char command[128], para[128];
//     scanu("%s %s", command, para);
//     printu("==========Command Start============\n\n");
//     int pid = fork();
//     if(pid == 0) {
//       int ret = exec(command, para);
//       if (ret == -1)
//       printu("exec failed!\n");
//     }
//     else
//     {
//       wait(pid);
//       printu("==========Command End============\n\n");
//     }
//   }
//   exit(0);
//   return 0;
// }

