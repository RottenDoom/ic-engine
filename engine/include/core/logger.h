#ifndef LOGGER_H
#define LOGGER_H

#include "defines.h"
#include <cstdlib>
#include <stdexcept>
#include <spdlog/fmt/ostr.h>
#include <spdlog/spdlog.h>

namespace ic
{

struct ErrorHandlingConfig
{
        bool exitOnError     = false;  // Exit on ERROR level
        bool exitOnCritical  = true;   // Exit on CRITICAL level (recommended)
        bool throwOnError    = false;  // Throw exception on ERROR level
        bool throwOnCritical = false;  // Throw exception on CRITICAL level
};

// Custom exception classes
class IC_API EngineException : public std::runtime_error
{
public:
        explicit EngineException(const std::string &message) : std::runtime_error(message) {}
};

class IC_API CriticalEngineException : public std::runtime_error
{
public:
        explicit CriticalEngineException(const std::string &message) : std::runtime_error(message) {}
};
class IC_API Logger
{
public:
        static void Init();

        static std::shared_ptr<spdlog::logger> &GetCoreLogger();
        static std::shared_ptr<spdlog::logger> &GetClientLogger();

        // exception handling configuration
        static void                 SetErrorHandling(const ErrorHandlingConfig &config);
        static ErrorHandlingConfig &GetErrorHandlingConfig();

        static void HandleError(const std::string &message, bool isCritical = false);

private:
        // fix:
        // https://stackoverflow.com/questions/73511416/using-a-static-class-fuction-causes-a-linker-error-thanks-to-an-unresolved-exte
        static std::shared_ptr<spdlog::logger> s_CoreLogger;
        static std::shared_ptr<spdlog::logger> s_ClientLogger;  // https://github.com/gabime/spdlog/issues/1505
                                                                // this might be helpfull
        static ErrorHandlingConfig s_ErrorConfig;
};

}  // namespace ic

// core log macros
#define IC_CORE_WARN(...) ::ic::Logger::GetCoreLogger()->warn(__VA_ARGS__)
#define IC_CORE_INFO(...) ::ic::Logger::GetCoreLogger()->info(__VA_ARGS__)
#define IC_CORE_TRACE(...) ::ic::Logger::GetCoreLogger()->trace(__VA_ARGS__)
#define IC_CORE_ERROR(...)                                                                                             \
        do                                                                                                             \
        {                                                                                                              \
                ::ic::Logger::GetCoreLogger()->error(__VA_ARGS__);                                                     \
                ::ic::Logger::HandleError(fmt::format(__VA_ARGS__), false);                                            \
        } while (0)

#define IC_CORE_CRITICAL(...)                                                                                          \
        do                                                                                                             \
        {                                                                                                              \
                ::ic::Logger::GetCoreLogger()->critical(__VA_ARGS__);                                                  \
                ::ic::Logger::HandleError(fmt::format(__VA_ARGS__), true);                                             \
        } while (0)

// client log macros
#define IC_WARN(...) ::ic::Logger::GetClientLogger()->warn(__VA_ARGS__)
#define IC_INFO(...) ::ic::Logger::GetClientLogger()->info(__VA_ARGS__)
#define IC_TRACE(...) ::ic::Logger::GetClientLogger()->trace(__VA_ARGS__)
#define IC_ERROR(...)                                                                                                  \
        do                                                                                                             \
        {                                                                                                              \
                ::ic::Logger::GetClientLogger()->error(__VA_ARGS__);                                                   \
                ::ic::Logger::HandleError(fmt::format(__VA_ARGS__), false);                                            \
        } while (0)

#define IC_CRITICAL(...)                                                                                               \
        do                                                                                                             \
        {                                                                                                              \
                ::ic::Logger::GetClientLogger()->critical(__VA_ARGS__);                                                \
                ::ic::Logger::HandleError(fmt::format(__VA_ARGS__), true);                                             \
        } while (0)

// error handling macros
#define IC_ASSERT(condition, ...)                                                                                      \
        do                                                                                                             \
        {                                                                                                              \
                if (!(condition))                                                                                      \
                {                                                                                                      \
                        IC_CRITICAL("Assertion failed: {}", fmt::format(__VA_ARGS__));                                 \
                }                                                                                                      \
        } while (0)

#define IC_CORE_ASSERT(condition, ...)                                                                                 \
        do                                                                                                             \
        {                                                                                                              \
                if (!(condition))                                                                                      \
                {                                                                                                      \
                        IC_CORE_CRITICAL("Assertion failed: {}", fmt::format(__VA_ARGS__));                            \
                }                                                                                                      \
        } while (0)

#define IC_FATAL_IF(condition, ...)                                                                                    \
        do                                                                                                             \
        {                                                                                                              \
                if (condition)                                                                                         \
                {                                                                                                      \
                        IC_CRITICAL(__VA_ARGS__);                                                                      \
                }                                                                                                      \
        } while (0)

#define IC_CORE_FATAL_IF(condition, ...)                                                                               \
        do                                                                                                             \
        {                                                                                                              \
                if (condition)                                                                                         \
                {                                                                                                      \
                        IC_CORE_CRITICAL(__VA_ARGS__);                                                                 \
                }                                                                                                      \
        } while (0)

#define IC_THROW_IF(condition, ...)                                                                                    \
        do                                                                                                             \
        {                                                                                                              \
                if (condition)                                                                                         \
                {                                                                                                      \
                        std::string msg = fmt::format(__VA_ARGS__);                                                    \
                        IC_ERROR("Throwing exception: {}", msg);                                                       \
                        throw ::ic::EngineException(msg);                                                              \
                }                                                                                                      \
        } while (0)

#define IC_CORE_THROW_IF(condition, ...)                                                                               \
        do                                                                                                             \
        {                                                                                                              \
                if (condition)                                                                                         \
                {                                                                                                      \
                        std::string msg = fmt::format(__VA_ARGS__);                                                    \
                        IC_CORE_ERROR("Throwing exception: {}", msg);                                                  \
                        throw ::ic::EngineException(msg);                                                              \
                }                                                                                                      \
        } while (0)

#endif