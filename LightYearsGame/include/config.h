#pragma once
#include <string>

std::string GetResourceDir()
{
#ifdef NDEBUG //release
    return "assets/";
#else
    return "E:/Programming exercises/LightYearsGame/LightYearsGame/assets/";
#endif
}
