module;
#include <cassert>
export module elf:ehdr;
import std;
import utils;
import :alias;
import :endian;
import :enums;
using namespace std::literals;
export {
#define asignar(x, y) x = to_single<std::remove_cvref_t<decltype(x)>>(y)
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto elftoh(const T& n, const EI_DATA& endian) -> T {
	switch (endian) {
		case EI_DATA::ELFDATANONE: throw std::runtime_error{"mal"};
		case EI_DATA::ELFDATA2LSB: return letoh(n);
		case EI_DATA::ELFDATA2MSB: return betoh(n);
		default: throw std::runtime_error{"mal"};
	}
}
template <typename T>
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto htoelf(const T& n, const EI_DATA& endian) -> T {
	switch (endian) {
		case EI_DATA::ELFDATANONE: throw std::runtime_error{"mal"};
		case EI_DATA::ELFDATA2LSB: return htole(n);
		case EI_DATA::ELFDATA2MSB: return htobe(n);
		default: throw std::runtime_error{"mal"};
	}
}
struct E_IDENT {
	std::array<unsigned char, 4uz> ei_mag{};
	EI_CLASS ei_class{};
	EI_DATA ei_data{};
	E_VERSION ei_version{};
	std::byte ei_osabi{};
	std::byte ei_abiversion{};
};
constexpr void verificar(const E_IDENT& elfo) {
	assert(elfo.ei_class != EI_CLASS::ELFCLASSNONE);
	assert(elfo.ei_data != EI_DATA::ELFDATANONE);
	assert(elfo.ei_version == E_VERSION::EV_CURRENT);
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const E_IDENT& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	resultado.reserve(std::to_underlying(IdentificationIndexes::EI_NIDENT));
	resultado.append_range(std::as_bytes(std::span{elfo.ei_mag}));
	assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_CLASS));
	resultado.append_range(std::as_bytes(std::span{&unmove(static_cast<std::byte>(elfo.ei_class)), 1uz}));
	assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_DATA));
	resultado.append_range(std::as_bytes(std::span{&unmove(static_cast<std::byte>(elfo.ei_data)), 1uz}));
	assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_VERSION));
	resultado.append_range(std::as_bytes(std::span{&unmove(static_cast<std::byte>(elfo.ei_version)), 1uz}));
	assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_OSABI));
	resultado.append_range(std::as_bytes(std::span{&unmove(static_cast<std::byte>(elfo.ei_osabi)), 1uz}));
	assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_ABIVERSION));
	resultado.append_range(std::as_bytes(std::span{&unmove(static_cast<std::byte>(elfo.ei_abiversion)), 1uz}));
	assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_PAD));
	resultado.append_range(std::views::repeat(
		std::byte{},
		std::to_underlying(IdentificationIndexes::EI_NIDENT) -
			std::to_underlying(IdentificationIndexes::EI_PAD)));
	assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_NIDENT));
	return resultado;
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerEIdent(const std::span<const std::byte>& in) -> E_IDENT {
	assert(in.size() == std::to_underlying(IdentificationIndexes::EI_NIDENT)); // contract
	E_IDENT resultado;
	asignar(resultado.ei_mag[0uz], (in.subspan<std::to_underlying(IdentificationIndexes::EI_MAG0), 1uz>()));
	asignar(resultado.ei_mag[1uz], (in.subspan<std::to_underlying(IdentificationIndexes::EI_MAG1), 1uz>()));
	asignar(resultado.ei_mag[2uz], (in.subspan<std::to_underlying(IdentificationIndexes::EI_MAG2), 1uz>()));
	asignar(resultado.ei_mag[3uz], (in.subspan<std::to_underlying(IdentificationIndexes::EI_MAG3), 1uz>()));
	asignar(resultado.ei_class, (in.subspan<std::to_underlying(IdentificationIndexes::EI_CLASS), 1uz>()));
	asignar(resultado.ei_data, (in.subspan<std::to_underlying(IdentificationIndexes::EI_DATA), 1uz>()));
	asignar(resultado.ei_version, (in.subspan<std::to_underlying(IdentificationIndexes::EI_VERSION), 1uz>()));
	asignar(resultado.ei_osabi, (in.subspan<std::to_underlying(IdentificationIndexes::EI_OSABI), 1uz>()));
	asignar(resultado.ei_abiversion, (in.subspan<std::to_underlying(IdentificationIndexes::EI_ABIVERSION), 1uz>()));
	return resultado;
}
struct Elf32_Ehdr {
	static constexpr std::size_t serialSize{std::to_underlying(IdentificationIndexes::EI_NIDENT) + 36uz}; // bytes
	E_IDENT e_ident;
	E_TYPE e_type{};
	E_MACHINE e_machine{};
	E_VERSION e_version{};
	Elf32_Addr e_entry{};
	Elf32_Off e_phoff{};
	Elf32_Off e_shoff{};
	Elf32_Word e_flags{};
	Elf32_Half e_ehsize{};
	Elf32_Half e_phentsize{};
	Elf32_Half e_phnum{};
	Elf32_Half e_shentsize{};
	Elf32_Half e_shnum{};
	Elf32_Half e_shstrndx{};
};
constexpr void verificar(const Elf32_Ehdr& elfo) {
	verificar(elfo.e_ident);
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const Elf32_Ehdr& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	resultado.reserve(Elf32_Ehdr::serialSize);
	resultado.append_range(serializar(elfo.e_ident));
	// assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_NIDENT));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Half>(elfo.e_type), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Half>(elfo.e_machine), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Word>(elfo.e_version), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Addr>(elfo.e_entry), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Off>(elfo.e_phoff), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Off>(elfo.e_shoff), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Word>(elfo.e_flags), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Half>(elfo.e_ehsize), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Half>(elfo.e_phentsize), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Half>(elfo.e_phnum), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Half>(elfo.e_shentsize), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Half>(elfo.e_shnum), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf32_Half>(elfo.e_shstrndx), elfo.e_ident.ei_data)), 1uz}));
	assert(resultado.size() == Elf32_Ehdr::serialSize);
	return resultado;
}
struct Elf64_Ehdr {
	static constexpr std::size_t serialSize{std::to_underlying(IdentificationIndexes::EI_NIDENT) + 48uz}; // bytes
	E_IDENT e_ident;
	E_TYPE e_type{};
	E_MACHINE e_machine{};
	E_VERSION e_version{};
	Elf64_Addr e_entry{};
	Elf64_Off e_phoff{};
	Elf64_Off e_shoff{};
	Elf64_Word e_flags{};
	Elf64_Half e_ehsize{};
	Elf64_Half e_phentsize{};
	Elf64_Half e_phnum{};
	Elf64_Half e_shentsize{};
	Elf64_Half e_shnum{};
	Elf64_Half e_shstrndx{};
};
constexpr void verificar(const Elf64_Ehdr& elfo) {
	verificar(elfo.e_ident);
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const Elf64_Ehdr& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	resultado.reserve(Elf64_Ehdr::serialSize);
	resultado.append_range(serializar(elfo.e_ident));
	// assert(resultado.size() == std::to_underlying(IdentificationIndexes::EI_NIDENT));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Half>(elfo.e_type), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Half>(elfo.e_machine), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Word>(elfo.e_version), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Addr>(elfo.e_entry), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Off>(elfo.e_phoff), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Off>(elfo.e_shoff), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Word>(elfo.e_flags), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Half>(elfo.e_ehsize), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Half>(elfo.e_phentsize), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Half>(elfo.e_phnum), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Half>(elfo.e_shentsize), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Half>(elfo.e_shnum), elfo.e_ident.ei_data)), 1uz}));
	resultado.append_range(std::as_bytes(std::span{&unmove(htoelf(static_cast<Elf64_Half>(elfo.e_shstrndx), elfo.e_ident.ei_data)), 1uz}));
	assert(resultado.size() == Elf64_Ehdr::serialSize);
	return resultado;
}
// #define asignar_byteswap(x, y)                                              \
// 	x = static_cast<std::remove_cvref_t<decltype(x)>>(elftoh(                 \
// 		to_single<std::underlying_type_t<std::remove_cvref_t<decltype(x)>>>(y), \
// 		resultado.e_ident.ei_data))
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerEhdr(const std::span<const std::byte>& in) -> std::variant<Elf32_Ehdr, Elf64_Ehdr> {
	std::variant<Elf32_Ehdr, Elf64_Ehdr> resultado;
	const auto offset{0uz}; // incremental
	const auto e_ident{leerEIdent(in.subspan<offset, std::to_underlying(IdentificationIndexes::EI_NIDENT)>())};
	switch (e_ident.ei_class) {
		case EI_CLASS::ELFCLASSNONE: throw std::runtime_error{"mal"};
		case EI_CLASS::ELFCLASS32:
			resultado = Elf32_Ehdr{};
			break;
		case EI_CLASS::ELFCLASS64:
			resultado = Elf64_Ehdr{};
			break;
		default: throw std::runtime_error{"mal"};
	}
	// 	// resultado.e_type = static_cast<std::remove_cvref_t<decltype(resultado.e_type)>>(elftoh(
	// 	// 	to_single<std::underlying_type_t<std::remove_cvref_t<decltype(resultado.e_type)>>>(
	// 	// 		in.subspan<
	// 	// 			std::to_underlying(IdentificationIndexes::EI_NIDENT),
	// 	// 			sizeof(resultado.e_type)>()),
	// 	// 	resultado.e_ident.ei_data));
	// 	asignar_byteswap(resultado.e_type, (in.subspan<std::to_underlying(IdentificationIndexes::EI_NIDENT), sizeof(resultado.e_type)>()));
	return resultado;
}
}