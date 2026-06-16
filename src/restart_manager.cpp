#include <cstdlib>
#include <unistd.h>
#include <time.h>

#include "includes/restart_manager.hpp"
#include "includes/rcwatch_types.hpp"

int 
restart_service(struct service_config & service)
{
	time_t now = time(NULL);

	system(service.restart_cmd.c_str());
	service.last_restart = now;
	service.restart_counter++;

	return 0;
}
