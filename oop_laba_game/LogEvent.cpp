#include "LogEvent.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

LogEvent::LogEvent(const std::string& level, const std::string& source, const std::string& message)
	: timestamp(getCurrentTimestamp()), level(level), source(source), message(message) {
}

std::string LogEvent::getCurrentTimestamp() {
	auto now = std::chrono::system_clock::now();
	std::time_t time = std::chrono::system_clock::to_time_t(now);

	std::tm localTime;
	localtime_s(&localTime, &time);

	std::ostringstream stream;
	stream << std::put_time(&localTime, "%Y-%m-%dT%H:%M:%S");

	return stream.str();
}
