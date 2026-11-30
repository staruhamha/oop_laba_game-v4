#include "TextFormatter.h"
#include "LogEvent.h"
#include <sstream>

std::string TextFormatter::format(const LogEvent& event) {
	std::ostringstream stream;

	stream << "[" << event.timestamp << "] "
		<< "[" << event.level << "] "
		<< "[" << event.source << "] "
		<< event.message;

	return stream.str();
}
