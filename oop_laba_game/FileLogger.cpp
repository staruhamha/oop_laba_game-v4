
#include "FileLogger.h"
#include "ILogFormatter.h"
#include "LogEvent.h"
#include <stdexcept>

FileLogger::FileLogger(const std::string& filename) : file_(filename, std::ios::app) {
	if (!file_.is_open()) {
		throw std::runtime_error("Не удалось открыть файл логирования");
	}
}

FileLogger::~FileLogger() {
	if (file_.is_open()) {
		file_.close();
	}
}

void FileLogger::log(const LogEvent& event) {
	if (!file_.is_open()) {
		throw std::runtime_error("Файл логирования не открыт");
	}

	if (formatter_) {
		file_ << formatter_->format(event) << std::endl;
	}
	else {
		file_ << "[" << event.timestamp << "] "
			<< "[" << event.level << "] "
			<< "[" << event.source << "] "
			<< event.message << std::endl;
	}

	if (!file_) {
		throw std::runtime_error("Ошибка записи в файл логирования");
	}
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
	formatter_ = formatter;
}
