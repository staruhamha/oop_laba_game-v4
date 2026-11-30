#pragma once

#include "ILogger.h"
#include <memory>
#include <fstream>
#include <string>

class ILogFormatter;

class FileLogger : public ILogger {
private:
	std::ofstream file_;
	std::shared_ptr<ILogFormatter> formatter_;

public:
	FileLogger(const std::string& filename);
	~FileLogger() override;

	FileLogger(const FileLogger&) = delete;
	FileLogger& operator=(const FileLogger&) = delete;

	void log(const LogEvent& event) override;
	void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};