#include <signal.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/proc.h>
#include <sys/user.h>
#include <sys/sysctl.h>
#include <stdio.h>

/**

*/
int 
is_alive (pid_t pid)
{
    if (kill(pid, 0) == 0 || errno == EPERM)
        return (1);
    else 
        return (0);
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
		return 1;
	}

	if (len == 0)
	{
		return 0;
	}

	if (kp.ki_stat == SZOMB)
		return 1;

	return 0;
}
