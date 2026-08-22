#pragma once

#include <stdio.h>
#include <memory>
#include <map>
#include <unordered_map>
#include <vector>

namespace ly
{
    template<typename T>
    using unique = std::unique_ptr<T>;
    
    template<typename T>
    using shared = std::shared_ptr<T>;
    
    template<typename T>
    using weak = std::weak_ptr<T>;
    
    template<typename T>
    using list = std::vector<T>;
    
    template<typename keyType, typename valType, typename Pr = std::less<keyType>>
    using map = std::map<keyType, valType, Pr>;
    
    template<typename keyType, typename valType, typename hasher = std::hash<keyType>>
    using dictionary = std::unordered_map<keyType, valType, hasher>;
// a macro
    
#define LOG(M, ...) printf(M "\n", ##__VA_ARGS__)
}