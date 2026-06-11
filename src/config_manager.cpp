#include "includes/config_manager.hpp"

#include <fstream>
#include <stdexcept>





Config_manager::Config_manager(const std::string& config_path)
    : c_path(config_path)
{
}






std::vector<service_config> Config_manager::parse()
{
    std::ifstream file(c_path);

    if (!file)
        throw std::runtime_error("cannot open config file");

    std::string cmd;

    std::vector<service_config> services;

    while (file >> cmd)
    {
        if (cmd == "service")
        {
            service_config service = {};

            while (file >> cmd)
            {
                if (cmd == "service_name")
                {
                    file >> cmd;
                    service.service_name = cmd;
                }
                else if (cmd == "pid_file")
                {
                    file >> cmd;
                    service.pid_file = cmd;
                }
                else if (cmd == "start_cmd")
                {
                    file >> cmd;
                    service.start_cmd = cmd;
                }
                else if (cmd == "stop_cmd")
                {
                    file >> cmd;
                    service.stop_cmd = cmd;
                }
                else if (cmd == "restart_cmd")
                {
                    file >> cmd;
                    service.restart_cmd = cmd;
                }
                else if (cmd == "check_interval")
                {
                    file >> cmd;
                    service.check_interval = std::stoi(cmd);
                }
                else if (cmd == "max_restart")
                {
                    file >> cmd;
                    service.max_restart = std::stoi(cmd);
                }
                else if (cmd == "restart_window")
                {
                    file >> cmd;
                    service.restart_window = std::stoi(cmd);
                }
                else if (cmd == "backoff_method")
                {
                    file >> cmd;

                    if (cmd == "Fixed")
                        service.backoff_method = BACKOFF_FIXED;
                    else if (cmd == "Linear")
                        service.backoff_method = BACKOFF_LINEAR;
                    else if (cmd == "Exponential")
                        service.backoff_method = BACKOFF_EXPONENTIAL;
                }
                else if (cmd == "delay_time")
                {
                    file >> cmd;
                    service.delay_time = std::stoi(cmd);
                }
                else if (cmd == "end_service")
                {
                    services.push_back(service);
                    break;
                }
            }
        }
    }

    return services;
}
