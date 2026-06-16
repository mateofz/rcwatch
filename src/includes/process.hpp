#ifndef PROCESS_HPP
#define PROCESS_HPP

#include <string>
#include <sys/types.h>

class Process_checker
{
private:
	pid_t pid;
	std::string err_buffer;

public:
	Process_checker(pid_t pid_);

	std::string get_PC_error_buffer() const;

	bool check_by_signal();
	bool process_is_zombie();
	bool process_alive();
};



pid_t get_pid_by_pidfile (std::string pidfile_path);


#endif
