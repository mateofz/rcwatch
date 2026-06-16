#include <csignal>
#include <time.h>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <csignal>
#include <unistd.h>

#include "includes/rcwatch_types.hpp"
#include "includes/config_manager.hpp"
#include "includes/process.hpp"
#include "includes/privilege.hpp"
#include "includes/ipc.hpp"
#include "includes/restart_manager.hpp"


void rcwatch_watcher();
void rcwatch_supervisor ();


std::vector<struct service_config> services;
int fd[2];
volatile sig_atomic_t running = 1;


void 
safe_exit_sig_handler (int sig) 
{
	running = 0;
}





int 
main () 
{
	Config_manager config("rcwatch.conf");
	services = config.parse();

	if (create_pipe(fd) != 0)
		std::cerr << "error in create pipe";

	int child_pid;
	if ((child_pid = fork()) == -1)
		std::cerr << "error in forK()";	



	if (child_pid != 0)
	{
		std::signal (SIGINT, safe_exit_sig_handler);
		rcwatch_supervisor();
		
	}

	else
		rcwatch_watcher();

}






void 
rcwatch_supervisor ()
{
	close(fd[1]);

	std::cout
	<< "[supervisor] started pid="
	<< getpid()
	<< "\n";

	while (running)
	{
		char buffer[256] = {};
		int n = read(fd[0], buffer, sizeof(buffer) - 1);

		if (n <= 0)
			continue;

		buffer[n] = '\0';

		std::string buff(buffer);

		std::cout
		<< "[supervisor] event received: "
		<< buff
		<< "\n";


		for (auto &s : services)
		{
			pid_t pid = get_pid_by_pidfile(s.pid_file);

			if (s.service_name == buff)
			{
				std::cout
				<< "[supervisor] checking service: "
				<< s.service_name
				<< " pid="
				<< pid
				<< "\n";


				Process_checker pc(pid);
				time_t now = time(NULL);


				if (!pc.process_alive())
				{
					std::cout
					<< "[supervisor] "
					<< s.service_name
					<< " is dead\n";


					if (now - s.last_restart < s.delay_time)
					{
						std::cout
						<< "[supervisor] restart delayed\n";
						continue;
					}


					if ((now - s.window_time_start) > s.restart_window
						|| s.window_time_start == 0)
					{
						std::cout
						<< "[supervisor] new restart window\n";

						s.window_time_start = now;
						s.restart_counter = 0;

						restart_service(s);

					}
					else if (s.restart_counter < s.max_restart)
					{
						std::cout
						<< "[supervisor] restarting "
						<< s.service_name
						<< " attempt="
						<< s.restart_counter + 1
						<< "\n";

						restart_service(s);
					}
					else
					{
						std::cout
						<< "[supervisor] max restart reached for "
						<< s.service_name
						<< "\n";
					}
				}
			}
		}
	}


	std::cout
	<< "[supervisor] stopped\n";
}






void
rcwatch_watcher()
{
	close(fd[0]);

	privilege_drop("nobody");


	std::cout
	<< "[watcher] started pid="
	<< getpid()
	<< "\n";


	while (running)
	{
		for (auto &s : services)
		{
			time_t now = time(NULL);

			if ((now - s.last_check) >= s.check_interval)
			{
				pid_t pid = get_pid_by_pidfile(s.pid_file);

				Process_checker pc(pid);


				if (!pc.process_alive())
				{
					std::cout
					<< "[watcher] detected dead service "
					<< s.service_name
					<< " pid="
					<< pid
					<< "\n";


					write(fd[1],
					      s.service_name.c_str(),
					      s.service_name.size());
				}
				else
				{
					std::cout
					<< "[watcher] "
					<< s.service_name
					<< " ok\n";
				}


				s.last_check = now;
			}
		}

		sleep(1);
	}


	std::cout
	<< "[watcher] stopped\n";
}
