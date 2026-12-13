module;
// #include <endian.h>
// #include <bits/endian.h>
export module elf:endian;
import std;
import utils;
import :alias;
using namespace std::literals;
export {
// plantillas
template <typename T>
constexpr auto betoh(const T& n) -> T {
	if constexpr (std::endian::native == std::endian::little) {
		return std::byteswap(n);
	} else if constexpr (std::endian::native == std::endian::big) {
		return n;
	} else {
		throw std::runtime_error{"mal"};
	}
}
// template <>
// constexpr auto betoh(const std::uint16_t& n) -> std::uint16_t {
// 	return be16toh(n);
// }
// template <>
// constexpr auto betoh(const std::uint32_t& n) -> std::uint32_t {
// 	return be32toh(n);
// }
// template <>
// constexpr auto betoh(const std::uint64_t& n) -> std::uint64_t {
// 	return be64toh(n);
// }
template <typename T>
constexpr auto htobe(const T& n) -> T {
	if constexpr (std::endian::native == std::endian::little) {
		return std::byteswap(n);
	} else if constexpr (std::endian::native == std::endian::big) {
		return n;
	} else {
		throw std::runtime_error{"mal"};
	}
}
// template <>
// constexpr auto htobe(const std::uint16_t& n) -> std::uint16_t {
// 	return htobe16(n);
// }
// template <>
// constexpr auto htobe(const std::uint32_t& n) -> std::uint32_t {
// 	return htobe32(n);
// }
// template <>
// constexpr auto htobe(const std::uint64_t& n) -> std::uint64_t {
// 	return htobe64(n);
// }
template <typename T>
constexpr auto htole(const T& n) -> T {
	if constexpr (std::endian::native == std::endian::little) {
		return n;
	} else if constexpr (std::endian::native == std::endian::big) {
		return std::byteswap(n);
	} else {
		throw std::runtime_error{"mal"};
	}
}
// template <>
// constexpr auto htole(const std::uint16_t& n) -> std::uint16_t {
// 	return htole16(n);
// }
// template <>
// constexpr auto htole(const std::uint32_t& n) -> std::uint32_t {
// 	return htole32(n);
// }
// template <>
// constexpr auto htole(const std::uint64_t& n) -> std::uint64_t {
// 	return htole64(n);
// }
template <typename T>
constexpr auto letoh(const T& n) -> T {
	if constexpr (std::endian::native == std::endian::little) {
		return n;
	} else if constexpr (std::endian::native == std::endian::big) {
		return std::byteswap(n);
	} else {
		throw std::runtime_error{"mal"};
	}
}
// template <>
// constexpr auto letoh(const std::uint16_t& n) -> std::uint16_t {
// 	return le16toh(n);
// }
// template <>
// constexpr auto letoh(const std::uint32_t& n) -> std::uint32_t {
// 	return le32toh(n);
// }
// template <>
// constexpr auto letoh(const std::uint64_t& n) -> std::uint64_t {
// 	return le64toh(n);
// }
}