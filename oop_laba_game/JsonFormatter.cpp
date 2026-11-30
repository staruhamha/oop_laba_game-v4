#include "JsonFormatter.h"
#include "LogEvent.h"
#include <sstream>

std::string JsonFormatter::format(const LogEvent& event) {
	auto escapeJson = [](const std::string& value) {
		std::ostringstream escaped;

		for (char ch : value) {
			switch (ch) {
			case '"':
				escaped << "\\\"";
				break;
			case '\\':
				escaped << "\\\\";
				break;
			case '\n':
				escaped << "\\n";
				break;
			case '\r':
				escaped << "\\r";
				break;
			case '\t':
				escaped << "\\t";
				break;
			default:
				escaped << ch;
				break;
			}
		}

		return escaped.str();
		};

	std::ostringstream stream;

	stream << "{\"timestamp\": \"" << escapeJson(event.timestamp)
		<< "\", \"level\": \"" << escapeJson(event.level)
		<< "\", \"source\": \"" << escapeJson(event.source)
		<< "\", \"message\": \"" << escapeJson(event.message)
		<< "\"}";

	return stream.str();
}
