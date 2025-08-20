#include "Logger.h"
#include <chrono>
#include <iomanip>
#include <sstream>

Logger::Logger(std::unique_ptr<ILogWriter> writer, LogLevel defaultLevel): writer_(std::move(writer)), defaultLevel_(defaultLevel) {

}

void Logger::log(const std::string& message, LogLevel level){
    if(level < defaultLevel_)
        return; //игнорирование сообщения если уровень ниже дефолта

    // Преобразуем уровень в строку для читаемости логов
    std::string lvl_str;
    switch(level){
    case LogLevel::FIRST_LVL: lvl_str = "FIRST_LVL"; break;
    case LogLevel::SECOND_LVL: lvl_str = "SECOND_LVL"; break;
    case LogLevel::THIRD_LVL: lvl_str = "THIRD_LVL"; break;
    }
    // Получаем текущее время в формате YYYY-MM-DD HH:MM:SS
    auto datetime_now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(datetime_now);
    std::tm local = *std::localtime(&tt);

    std::ostringstream datetime_oss;
    datetime_oss << std::put_time(&local, "%Y-%m-%d %H:%M:%S");

    std::string formatted = "[" + datetime_oss.str() + "]" + " [" + lvl_str + "] " + message;

    std::lock_guard<std::mutex> lock(mutex_); // блокируем поток чтобы при многопоточной записи не накладывались сообщениядруг на друга
    writer_->writeIn(formatted);
}

void Logger::log(const std::string& message){
    log(message, defaultLevel_);
}

void Logger::setDefaultLevel(LogLevel newDefaultLevel) {
    defaultLevel_ = newDefaultLevel;
}
