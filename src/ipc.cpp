#include <unistd.h>
#include "includes/ipc.hpp"



int 
create_pipe (int fd[2])
{
	if (pipe(fd) != 0)
		return 1;
	return 0;
}


void
close_pipe (int fd[2])
{
	for (int i = 0 ; i < 2 ; i++)
		close(fd[i]);
}
