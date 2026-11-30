#include "NullLogger.h"

void NullLogger::log(const LogEvent& event) {
}

void NullLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
}
