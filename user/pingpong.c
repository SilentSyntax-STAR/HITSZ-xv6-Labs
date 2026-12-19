#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int p2c[2];
    int c2p[2];
    int parent_pid;
    int pid;
    char buf[4];

    if(pipe(p2c) < 0 || pipe(c2p) < 0){
        fprintf(2, "pipe failed\n");
        exit(1);
    }

    parent_pid = getpid();

    pid = fork();//创建子进程

    if(pid < 0){
        fprintf(2, "fork failed\n");
        exit(1);
    }

    if(pid == 0){
        // child: parent -> child
        close(p2c[1]);

        // child: child -> parent
        close(c2p[0]);

        read(p2c[0], buf, 4);

        printf("%d: received ping from pid %d\n",
               getpid(), parent_pid);

        write(c2p[1], "pong", 4);

        close(p2c[0]);
        close(c2p[1]);

        exit(0);
    } else {
        // parent: parent -> child
        close(p2c[0]);

        // parent: child -> parent
        close(c2p[1]);

        write(p2c[1], "ping", 4);

        read(c2p[0], buf, 4);

        printf("%d: received pong from pid %d\n",
               getpid(), pid);

        close(p2c[1]);
        close(c2p[0]);

        wait(0);

        exit(0);
    }
}