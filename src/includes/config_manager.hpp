#ifndef CONFIG_MANAGER_HPP
#define CONFIG_MANAGER_HPP

#include <string>
#include <vector>

#include "rcwatch_types.hpp"

class Config_manager
{
private:
    std::string c_path;

public:
    explicit Config_manager(const std::string& config_path);

    std::vector<service_config> parse();
};

#endif
