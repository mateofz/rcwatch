#include <csignal>
#include <time.h>
#include <cstdlib>
#include <string>
#include <vector>
#include <unistd.h>

#include "includes/rcwatch_types.hpp"
#include "includes/config_manager.hpp"
#include "includes/process.hpp"
#include "includes/privilege.hpp"
#include "includes/restart_manager.hpp"
#include "ipc/includes/ipc_pipe.hpp"
#include "includes/logger.hpp"


void rcwatch_watcher();
void rcwatch_supervisor();


std::vector<struct service_config> services;
IPC_pipe i_pipe;
volatile sig_atomic_t running = 1;


Logger logger("rcwatch");



void safe_exit_sig_handler(int sig)
{
    running = 0;
}



int main(int argc, char * argv[])
{
	
    if (argc < 1)
	    _exit(1);

    Config_manager config(argv[1]);
    services = config.parse();


    if (!i_pipe.create_pipe())
    {
        logger.error("failed to create IPC pipe");
        exit(1);
    }


    int child_pid;

    if ((child_pid = fork()) == -1)
    {
        logger.error("fork failed");
        exit(1);
    }



    if (child_pid != 0)
    {
        std::signal(SIGINT, safe_exit_sig_handler);

        logger.info(
            "starting supervisor process pid=" 
            + std::to_string(getpid())
        );

        rcwatch_supervisor();
    }
    else
    {
        rcwatch_watcher();
    }

}






void rcwatch_supervisor()
{
    i_pipe.close_write_end();


    logger.info(
        "supervisor started pid=" 
        + std::to_string(getpid())
    );


    while (running)
    {
        std::string buff = i_pipe.read_pipe();


        if (buff.empty())
            continue;


        logger.info(
            "event received: " + buff
        );


        for (auto &s : services)
        {
            if (s.service_name != buff)
                continue;


            pid_t pid = get_pid_by_pidfile(s.pid_file);


            logger.info(
                "checking service " 
                + s.service_name
                + " pid="
                + std::to_string(pid)
            );


            Process_checker pc(pid);

            time_t now = time(NULL);



            if (!pc.process_alive())
            {

                logger.warning(
                    "service "
                    + s.service_name
                    + " is dead"
                );


                if (now - s.last_restart < s.delay_time)
                {
                    logger.info(
                        "restart delayed for "
                        + s.service_name
                    );

                    continue;
                }



                if ((now - s.window_time_start) > s.restart_window
                    || s.window_time_start == 0)
                {

                    logger.info(
                        "new restart window for "
                        + s.service_name
                    );


                    s.window_time_start = now;
                    s.restart_counter = 0;


                    restart_service(s);
                }



                else if (s.restart_counter < s.max_restart)
                {

                    logger.info(
                        "restarting "
                        + s.service_name
                        + " attempt="
                        + std::to_string(s.restart_counter + 1)
                    );


                    restart_service(s);
                }



                else
                {

                    logger.error(
                        "max restart limit reached for "
                        + s.service_name
                    );
                }
            }
        }
    }


    logger.info("supervisor stopped");
}








void rcwatch_watcher()
{
    i_pipe.close_read_end();


    privilege_drop("nobody");


    logger.info(
        "watcher started pid="
        + std::to_string(getpid())
    );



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

                    logger.warning(
                        "detected dead service "
                        + s.service_name
                        + " pid="
                        + std::to_string(pid)
                    );


                    i_pipe.write_to_pipe(
                        s.service_name
                    );
                }


                else
                {

                    logger.info(
                        "service "
                        + s.service_name
                        + " healthy"
                    );

                }


                s.last_check = now;
            }
        }


        sleep(1);
    }



    logger.info("watcher stopped");
}
