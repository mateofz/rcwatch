#pragma once

#include <string>

class Logger
{
public:
    Logger(const std::string& name);
    ~Logger();

    void info(const std::string& msg);
    void warning(const std::string& msg);
    void error(const std::string& msg);
};
