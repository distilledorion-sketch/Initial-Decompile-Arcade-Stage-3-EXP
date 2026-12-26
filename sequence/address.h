// For structs that lie exactly as in the original's memory: an address there, and what is found at it.
#pragma once
#include <cstdint>

namespace idas3 {

template<class T>struct Address{std::uint32_t at;};         // where a T lies in the original's memory. 0: nowhere
template<class T>bool operator==(Address<T> a,Address<T> b){return a.at==b.at;}
template<class T>bool operator!=(Address<T> a,Address<T> b){return a.at!=b.at;}
}   // namespace idas3
