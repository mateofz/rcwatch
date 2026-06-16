#ifndef IPC_H
#define IPC_H


int create_pipe (int fd[2]);

void close_pipe (int fd[2]);

#endif
