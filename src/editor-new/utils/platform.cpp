#include "utils/platform.hpp"

#include <cerrno>
#include <string>

#if defined(__linux__) || defined(__APPLE__)
#include <unistd.h>
#else
#include <windows.h>
#endif

std::string getPlatErrorMessage(int err) { return "todo"; }
