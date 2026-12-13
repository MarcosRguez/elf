module;
// #include <endian.h>
// #include <bits/endian.h>
export module elf:endian;
import std;
import utils;
import :alias;
using namespace std::literals;
export {
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto betoh(const T& n) -> T {
	if constexpr (std::endian::native == std::endian::little) {
		return std::byteswap(n);
	} else if constexpr (std::endian::native == std::endian::big) {
		return n;
	} else {
		throw std::runtime_error{"mal"};
	}
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto htobe(const T& n) -> T {
	if constexpr (std::endian::native == std::endian::little) {
		return std::byteswap(n);
	} else if constexpr (std::endian::native == std::endian::big) {
		return n;
	} else {
		throw std::runtime_error{"mal"};
	}
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto htole(const T& n) -> T {
	if constexpr (std::endian::native == std::endian::little) {
		return n;
	} else if constexpr (std::endian::native == std::endian::big) {
		return std::byteswap(n);
	} else {
		throw std::runtime_error{"mal"};
	}
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto letoh(const T& n) -> T {
	if constexpr (std::endian::native == std::endian::little) {
		return n;
	} else if constexpr (std::endian::native == std::endian::big) {
		return std::byteswap(n);
	} else {
		throw std::runtime_error{"mal"};
	}
}
}