#include "Logger.h"
#include <cstdio>
#include <ctime>
#include <cstdarg>

namespace {

    #define CLR_RESET   "\033[0m"
    #define CLR_RED     "\033[31m"
    #define CLR_BRED    "\033[91m"
    #define CLR_GREEN   "\033[32m"
    #define CLR_YELLOW  "\033[33m"
    #define CLR_CYAN    "\033[36m"

    const char* LevelToStr(Logger::Level level) {
        switch (level) {
            case Logger::INFO:  return "INFO";
            case Logger::DEBUG: return "DEBUG";
            case Logger::ERROR: return "ERROR";
            case Logger::FATAL: return "FATAL";
            case Logger::WARN:  return "WARN";
            default:            return "UNKNOWN";
        }
    }

    const char* LevelToColor(Logger::Level level) {
        switch (level) {
            case Logger::INFO:  return CLR_RESET;
            case Logger::DEBUG: return CLR_GREEN;
            case Logger::WARN:  return CLR_YELLOW;
            case Logger::ERROR: return CLR_RED;
            case Logger::FATAL: return CLR_BRED;
            default:            return CLR_RESET;
        }
    }

    const char* GetLogPath() {
        return "server.log";
    }

    void InitOnce() {
        static bool done = false;
        if (done) return;

        FILE* file = fopen(GetLogPath(), "w");
        if (file) {
            time_t now = time(nullptr);
            struct tm* t = localtime(&now);
            fprintf(file,
                "--------------------------------------------------------------------------------\n"
                "LOG START: %02d-%02d-%04d %02d:%02d:%02d\n"
                "--------------------------------------------------------------------------------\n",
                t->tm_mday, t->tm_mon + 1, t->tm_year + 1900,
                t->tm_hour, t->tm_min, t->tm_sec
            );
            fclose(file);
        }
        done = true;
    }

    void LogWithVaList(Logger::Level level, const char* format, va_list args) {
        InitOnce();

        time_t now = time(nullptr);
        struct tm* t = localtime(&now);

        fprintf(
            (level >= Logger::ERROR) ? stderr : stdout,
            "%s(Main) %04d-%02d-%02d %02d:%02d:%02d [%s]: ",
            LevelToColor(level),
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
            t->tm_hour, t->tm_min, t->tm_sec,
            LevelToStr(level)
        );
        vfprintf((level >= Logger::ERROR) ? stderr : stdout, format, args);
        fprintf((level >= Logger::ERROR) ? stderr : stdout, "%s\n", CLR_RESET);

        FILE* file = fopen(GetLogPath(), "a");
        if (!file) return;

        fprintf(file,
            "(Main) %04d-%02d-%02d %02d:%02d:%02d [%s]: ",
            t->tm_year + 1900, t->tm_mon + 1, t->tm_mday,
            t->tm_hour, t->tm_min, t->tm_sec,
            LevelToStr(level)
        );
        vfprintf(file, format, args);
        fprintf(file, "\n");
        fclose(file);
    }
}

void Logger::Log(Level level, const char* format, ...) {
    va_list args;
    va_start(args, format);
    LogWithVaList(level, format, args);
    va_end(args);
}

void Logger::Info(const char* format, ...) {
    va_list args;
    va_start(args, format);
    LogWithVaList(INFO, format, args);
    va_end(args);
}

void Logger::Debug(const char* format, ...) {
    va_list args;
    va_start(args, format);
    LogWithVaList(DEBUG, format, args);
    va_end(args);
}

void Logger::Warn(const char* format, ...) {
    va_list args;
    va_start(args, format);
    LogWithVaList(WARN, format, args);
    va_end(args);
}

void Logger::Error(const char* format, ...) {
    va_list args;
    va_start(args, format);
    LogWithVaList(ERROR, format, args);
    va_end(args);
}

void Logger::Fatal(const char* format, ...) {
    va_list args;
    va_start(args, format);
    LogWithVaList(FATAL, format, args);
    va_end(args);
}