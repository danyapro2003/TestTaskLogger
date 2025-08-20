#include "FileLogWriter.h"

FileLogWriter::FileLogWriter(const std::string& filePath)
    : file_(filePath, std::ios::app) {}

FileLogWriter::~FileLogWriter() {
    if (file_.is_open())
        file_.close();
}

void FileLogWriter::writeIn(const std::string& msg) {
    file_ << msg << std::endl;
}
