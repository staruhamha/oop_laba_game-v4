#include "ConsoleLogger.h"
#include "ILogFormatter.h"
#include "LogEvent.h"
#include <iostream>

void ConsoleLogger::log(const LogEvent& event) {
	if (formatter_) {
		std::cout << formatter_->format(event) << std::endl;
	}
	else {
		std::cout << "[" << event.timestamp << "] "
			<< "[" << event.level << "] "
			<< "[" << event.source << "] "
			<< event.message << std::endl;
	}
}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
	formatter_ = formatter;
}
