#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>

#include "logger.h"
#include "filelogwriter.h"

struct Task {
    std::string msg;
    LogLevel lvl;
};

std::queue<Task> tasks;               ///< очередь сообщений для записи
std::mutex mtx;                       ///< мьютекс для синхронизации очереди
std::condition_variable cv;           ///< сигнализация воркеру
std::atomic<bool> running(true);      ///< индикатор работы приложения

/// Поток-воркер, который вытаскивает задачи из очереди и пишет их в лог.
/// Работает до тех пор, пока running == true.
void worker(Logger& logger) { //основной ворер, который занимается записью в файл
    while (running) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [] { return !tasks.empty() || !running; });

        while (!tasks.empty()) {
            Task t = tasks.front();
            tasks.pop();
            lock.unlock();

            logger.log(t.msg, t.lvl);

            lock.lock();
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: ./logger_app <logfile> <default_level>\n";
        return 1;
    }

    std::string filePath = argv[1];
    std::string defaultLvlStr = argv[2];
    LogLevel defaultLvl = LogLevel::FIRST_LVL;

    // Определяем уровень логирования по строковому аргументу
    if (defaultLvlStr == "SECOND_LVL") defaultLvl = LogLevel::SECOND_LVL;
    else if (defaultLvlStr == "THIRD_LVL") defaultLvl = LogLevel::THIRD_LVL;

    // Создаём логгер с записью в файл
    Logger logger(std::make_unique<FileLogWriter>(filePath), defaultLvl);

    // Запускаем отдельный поток для фоновой записи
    std::thread th(worker, std::ref(logger));

    // читаем пользовательский ввод и отправляем задачи в очередь
    std::string input;
    while (true) {
        std::getline(std::cin, input);
        if (input == "exit") break;

        // парсинг уровеня если он имеется, если нет то остается 1
        LogLevel lvl = defaultLvl;
        if (input.find("SECOND_LVL") != std::string::npos) {
            lvl = LogLevel::SECOND_LVL;
            input.erase(input.find("SECOND_LVL"));
        } else if (input.find("THIRD_LVL") != std::string::npos) {
            lvl = LogLevel::THIRD_LVL;
            input.erase(input.find("THIRD_LVL"));
        }

        {
            std::lock_guard<std::mutex> lock(mtx);
            tasks.push({input, lvl});
        }
        cv.notify_one(); // будим воркер
    }

    // останавливаем воркер и ждём его завершения
    running = false;
    cv.notify_all();
    th.join();

    return 0;
}
