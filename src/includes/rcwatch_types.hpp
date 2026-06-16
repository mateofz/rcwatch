#ifndef RCWATCH_TYPES_H 
#define RCWATCH_TYPES_H

#include <string>
#include <cstdint>
#include <time.h>



enum backoff_type
{
    BACKOFF_FIXED = 0,
    BACKOFF_LINEAR = 1,
    BACKOFF_EXPONENTIAL = 2
};


struct service_config
{
	std::string	service_name;

	/// pid file path
	std::string	pid_file;
	std::string	start_cmd;
	std::string	stop_cmd;
	std::string	restart_cmd;
	
	/// seconds between process health check
	uint32_t	check_interval = 10;

	/// maximum restart attempts within restart_window
	uint32_t	max_restart    = 5;
	uint32_t	restart_counter = 0;

	/// restart window in seconds
	time_t	restart_window = 60;
	time_t		window_time_start;


	backoff_type	backoff_method = BACKOFF_FIXED; 

	/// delay before restarts in seconds
	uint32_t	delay_time     = 1;

	time_t		last_check;
	time_t		last_restart;
};


#endif
