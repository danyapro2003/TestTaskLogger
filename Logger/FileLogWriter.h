#pragma once
#include <fstream>
#include "ILogWriter.h"


/// Реализация ILogWriter, которая пишет сообщения в текстовый файл
/// Файл открывается в режиме "append", чтобы логи накапливались
class FileLogWriter : public ILogWriter
{
public:
    FileLogWriter(const std::string& filePath);
    ~FileLogWriter() override;

    void writeIn(const std::string& msg) override;
private:
    std::ofstream file_;
};
