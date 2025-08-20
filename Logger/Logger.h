#pragma once
#include <string>
#include <memory>
#include "ILogWriter.h"
#include "LogLevel.h"
#include <mutex>


/// Класс Logger инкапсулирует логику форматирования сообщений
/// и делегирует запись конкретному "писателю" (например, в файл или в сокет)
/// Потокобезопасный: все вызовы log() защищены mutex_
class Logger
{
public:
    // writer      - конкретная стратегия записи (файл, сокет и т.п.)
    /// defaultLevel - минимальный уровень логирования (нижеэ этого уровня игнорируются сообщения)
    Logger(std::unique_ptr<ILogWriter> writer, LogLevel defaultLevel);

    /// Записывает сообщение с указанным уровнем
    void log(const std::string& message, LogLevel level);
    void log(const std::string& message); //перегрузка, чтобы можно было с одним аргументом логировать
    /// Позволяет изменить уровень логирования "на лету".
    void setDefaultLevel(LogLevel newDefaultLevel);

private:
    LogLevel defaultLevel_;                  ///< текущий минимальный уровень логирования
    std::unique_ptr<ILogWriter> writer_;     ///< обьект для физической записи
    std::mutex mutex_;                       ///< защита от одновременного доступа из нескольких потоков(конкретно используется при записи в файл)
};
