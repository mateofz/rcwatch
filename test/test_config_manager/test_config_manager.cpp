#include <cassert>
#include <iostream>

#include "../../src/includes/config_manager.hpp"

int main()
{
    Config_manager cfg("rcwatch.conf");

    auto services = cfg.parse();

    assert(!services.empty());

    assert(services[0].service_name == "sshd");
    assert(services[0].check_interval == 10);

    std::cout << "test_config_manager passed\n";
}
