#ifdef _WIN32
#pragma once
#include "../../hardware/core/deps/dirent/dirent.h"
#else
#include_next <dirent.h>
#endif
