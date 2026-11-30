#include "CsvFormatter.h"
#include "LogEvent.h"
#include <sstream>

std::string CsvFormatter::format(const LogEvent& event) {
	auto cleanField = [](const std::string& value) {
		std::string result = value;

		for (char& ch : result) {
			if (ch == ';' || ch == '\n' || ch == '\r') {
				ch = ' ';
			}
		}

		return result;
		};

	std::ostringstream stream;

	stream << cleanField(event.timestamp) << ";"
		<< cleanField(event.level) << ";"
		<< cleanField(event.source) << ";"
		<< cleanField(event.message);

	return stream.str();
}
