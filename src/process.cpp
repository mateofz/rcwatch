#include "includes/process.hpp"

#include <csignal>
#include <cstring>

#include <ctime>
#include <fstream>
#include <sys/proc.h>
#include <sys/user.h>
#include <sys/sysctl.h>

Process_checker::Process_checker(pid_t pid_)
	: pid(pid_)
{
}

std::string Process_checker::get_PC_error_buffer() const
{
	return err_buffer;
}

bool Process_checker::check_by_signal()
{
	if (kill(pid, 0) == 0)
		return true;

	if (errno == EPERM)
		return true;

	return false;
}

bool Process_checker::process_is_zombie()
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
		err_buffer = strerror(errno);
		return true;
	}

	if (len == 0)
	{
		err_buffer = "process not found";
		return false;
	}

	if (kp.ki_stat == SZOMB)
		return true;

	return false;
}

bool Process_checker::process_alive()
{
	if (!check_by_signal())
		return false;

	if (process_is_zombie())
		return false;

	return true;
}





pid_t get_pid_by_pidfile (std::string pidfile_path)
{
	std::ifstream file(pidfile_path);
	if (! file.is_open())
		return -1;
	std::string tmp;
	std::getline(file, tmp);
	return std::stoi(tmp);
}
