#pragma once


class Logger {
public:
    enum Level {
        INFO,
        DEBUG,
        ERROR,
        FATAL,
        WARN
    };

    static void Log(Level level, const char* format, ...);
    static void Info(const char* format, ...);
    static void Debug(const char* format, ...);
    static void Error(const char* format, ...);
    static void Fatal(const char* format, ...);
    static void Warn(const char* format, ...);
};


#define LogInfo(str, ...)  Logger::Info(str, ##__VA_ARGS__)
#define LogDebug(str, ...) Logger::Debug(str, ##__VA_ARGS__)
#define LogError(str, ...) Logger::Error(str, ##__VA_ARGS__)
#define LogFatal(str, ...) Logger::Fatal(str, ##__VA_ARGS__)
#define LogWarn(str, ...) Logger::Warn(str, ##__VA_ARGS__)
