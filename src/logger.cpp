#include "includes/logger.hpp"
#include <syslog.h>


Logger::Logger(const std::string& name)
{
    openlog(
        name.c_str(),
        LOG_PID | LOG_NDELAY,
        LOG_DAEMON
    );
}


Logger::~Logger()
{
    closelog();
}


void Logger::info(const std::string& msg)
{
    syslog(
        LOG_INFO,
        "%s",
        msg.c_str()
    );
}


void Logger::warning(const std::string& msg)
{
    syslog(
        LOG_WARNING,
        "%s",
        msg.c_str()
    );
}


void Logger::error(const std::string& msg)
{
    syslog(
        LOG_ERR,
        "%s",
        msg.c_str()
    );
}
