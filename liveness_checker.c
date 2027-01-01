#include <signal.h>
#include <errno.h>
#include <sys/proc.h>
#include <sys/user.h>
#include <sys/sysctl.h>
#include <stdio.h>

#include "liveness_checker.h"


/**

*/
int 
is_alive (pid_t pid)
{
    if (kill(pid, 0) == 0)
        return (ALIVE);

    if (errno == EPERM)
        return (ALIVE);

    if (errno == ESRCH) 
        return (NOT_ALIVE);

    return (UNKNOWN)
}





int 
is_zombie (pid_t pid)
{
	struct kinfo_proc kp;
	size_t len = sizeof(kp);

	int mib[4] = {
		CTL_KERN,
		KERN_PROC,
		KERN_PROC_PID,
		pid
	};

	if (sysctl(mib, 4, &kp, &len, NULL, 0) == -1)
	{
		return (ZOMBIE_UNKNOWN);
	}

	if (len == 0)
	{
		return (ZOMBIE_UNKNOWN);
	}

	if (kp.ki_stat == SZOMB)
		return ZOMBIE;

	return NOT_ZOMBIE;
}





int check_liveness (pid_t pid)
{
	if ((is_alive(pid) == ALIVE) && (is_zombie(pid) == NOT_ZOMBIE))
		return (ALIVE);
	return (NOT_ALIVE);
}