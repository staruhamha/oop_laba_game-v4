#pragma once

#include <memory>
#include <string>

class ILogFormatter;

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type);
