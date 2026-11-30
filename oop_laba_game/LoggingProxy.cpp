#include "LoggingProxy.h"
#include "ILogFormatter.h"
#include "LogEvent.h"
#include "ConsoleLogger.h"
#include "FileLogger.h"
#include "NullLogger.h"
#include "FormatterFactory.h"
#include <stdexcept>
#include <utility>

void LoggingProxy::log(const LogEvent& event) {
	if (currentLogger_) {
		currentLogger_->log(event);
	}
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
	formatter_ = formatter;

	if (currentLogger_) {
		currentLogger_->setFormatter(formatter_);
	}
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
	currentLogger_ = std::move(logger);

	if (currentLogger_) {
		currentLogger_->setFormatter(formatter_);
	}
}

void LoggingProxy::setLoggerFromString(const std::string& type) {
	if (type == "console") {
		setLogger(std::make_unique<ConsoleLogger>());
	}
	else if (type == "file") {
		setLogger(std::make_unique<FileLogger>("game.log"));
	}
	else if (type == "null") {
		setLogger(std::make_unique<NullLogger>());
	}
	else {
		throw std::invalid_argument("Неизвестный тип логгера: " + type);
	}
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
	if (type == "console") {
		setLogger(std::make_unique<ConsoleLogger>());
	}
	else if (type == "file") {
		setLogger(std::make_unique<FileLogger>(filename));
	}
	else if (type == "null") {
		setLogger(std::make_unique<NullLogger>());
	}
	else {
		throw std::invalid_argument("Неизвестный тип логгера: " + type);
	}
}

void LoggingProxy::setFormatterFromString(const std::string& type) {
	setFormatter(createFormatter(type));
}
