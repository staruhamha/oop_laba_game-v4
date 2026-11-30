#pragma once

#include "ILogger.h"
#include <memory>
#include <string>

class ILogFormatter;

class LoggingProxy : public ILogger {
private:
	std::unique_ptr<ILogger> currentLogger_;
	std::shared_ptr<ILogFormatter> formatter_;

public:
	LoggingProxy() = default;

	void log(const LogEvent& event) override;
	void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;

	void setLogger(std::unique_ptr<ILogger> logger);

	void setLoggerFromString(const std::string& type);
	void setLoggerFromString(const std::string& type, const std::string& filename);
	void setFormatterFromString(const std::string& type);

	LoggingProxy(const LoggingProxy& other) = delete;
	LoggingProxy& operator=(const LoggingProxy& other) = delete;
	LoggingProxy(LoggingProxy&& other) noexcept = default;
	LoggingProxy& operator=(LoggingProxy&& other) noexcept = default;
};

