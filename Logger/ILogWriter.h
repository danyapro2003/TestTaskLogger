#pragma once
#include <string>

class ILogWriter
{
public:
    ILogWriter() = default;
    virtual ~ILogWriter() = default;
    virtual void writeIn(const std::string& msg) = 0;
};
