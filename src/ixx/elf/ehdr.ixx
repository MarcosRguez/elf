module;
#include <cassert>
export module elf:ehdr;
import std;
import utils;
import :alias;
using namespace std::literals;
export {
#define asignar(x, y) x = to_single<std::remove_cvref_t<decltype(x)>>(y)
enum struct ObjectFileType : Elf32_Half {
	ET_NONE = 0,				// No file type
	ET_REL = 1,					// Relocatable file
	ET_EXEC = 2,				// Executable file
	ET_DYN = 3,					// Shared object file
	ET_CORE = 4,				// Core file
	ET_LOPROC = 0xFF00, // Processor-specific
	ET_HIPROC = 0xFFFF	// Processor-specific
};
enum struct Machine : Elf32_Half {
	ET_NONE = 0,				// No machine
	EM_M32 = 1,					// AT&T WE 32100
	EM_SPARC = 2,				// SPARC
	EM_386 = 3,					// Intel Architecture
	EM_68K = 4,					// Motorola 68000
	EM_88K = 5,					// Motorola 88000
	EM_860 = 7,					// Intel 80860
	EM_MIPS = 8,				// MIPS RS3000 Big-Endian
	EM_MIPS_RS4_BE = 10 // MIPS RS4000 Big-Endian
											// RESERVED //Reserved for future use
};
enum struct E_VERSION : Elf32_Word {
	EV_NONE = 0,	 // Invalid version
	EV_CURRENT = 1 // Current version
};
enum struct IdentificationIndexes : std::size_t {
	EI_MAG0 = 0,
	EI_MAG1 = 1,
	EI_MAG2 = 2,
	EI_MAG3 = 3,
	EI_CLASS = 4,
	EI_DATA = 5,
	EI_VERSION = 6,
	EI_PAD = 7,
	EI_NIDENT = 16,
};
enum struct EI_CLASS : std::uint8_t {
	ELFCLASSNONE = 0, // Invalid class
	ELFCLASS32 = 1,		// 32-bit objects
	ELFCLASS64 = 2		// 64-bit objects
};
enum struct EI_DATA : std::uint8_t {
	ELFDATANONE = 0, // Invalid data encoding
	ELFDATA2LSB = 1, // See below
	ELFDATA2MSB = 2	 // See below
};
struct E_IDENT {
	std::array<unsigned char, 4uz> ei_mag{};
	EI_CLASS ei_class{};
	EI_DATA ei_data{};
	E_VERSION ei_version{};
};
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr void verificar(const E_IDENT& elfo) {
	assert(elfo.ei_class != EI_CLASS::ELFCLASSNONE);
	assert(elfo.ei_data != EI_DATA::ELFDATANONE);
	assert(static_cast<E_VERSION>(elfo.ei_version) == E_VERSION::EV_CURRENT);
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
	E_IDENT resultado;
	asignar(resultado.ei_mag[0uz], (in.subspan<std::to_underlying(IdentificationIndexes::EI_MAG0), 1uz>()));
	asignar(resultado.ei_mag[1uz], (in.subspan<std::to_underlying(IdentificationIndexes::EI_MAG1), 1uz>()));
	asignar(resultado.ei_mag[2uz], (in.subspan<std::to_underlying(IdentificationIndexes::EI_MAG2), 1uz>()));
	asignar(resultado.ei_mag[3uz], (in.subspan<std::to_underlying(IdentificationIndexes::EI_MAG3), 1uz>()));
	asignar(resultado.ei_class, (in.subspan<std::to_underlying(IdentificationIndexes::EI_CLASS), 1uz>()));
	asignar(resultado.ei_data, (in.subspan<std::to_underlying(IdentificationIndexes::EI_DATA), 1uz>()));
	asignar(resultado.ei_version, (in.subspan<std::to_underlying(IdentificationIndexes::EI_VERSION), 1uz>()));
	return resultado;
}
struct Elf32_Ehdr {
	E_IDENT e_ident;
	ObjectFileType e_type{};
	Machine e_machine{};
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
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr void verificar(const Elf32_Ehdr& elfo) {
	verificar(elfo.e_ident);
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerEhdr(const std::span<const std::byte>& in) -> Elf32_Ehdr {
	Elf32_Ehdr resultado;
	resultado.e_ident = leerEIdent(in.subspan<0uz, std::to_underlying(IdentificationIndexes::EI_NIDENT)>());
	// resultado.e_ident = to_array<unsigned char>(in.subspan<0uz, std::to_underlying(IdentificationIndexes::EI_NIDENT)>());
	// // asignar(resultado.e_ident, in.subspan(0uz, std::to_underlying(IdentificationIndexes::EI_NIDENT)));
	// // asignar(resultado.e_ident, (in.subspan<0uz, std::to_underlying(IdentificationIndexes::EI_NIDENT)>()));
	// asignar(resultado.e_machine, (in.subspan<std::to_underlying(IdentificationIndexes::EI_NIDENT), sizeof(resultado.e_machine)>()));
	// resultado = *reinterpret_cast<const Elf32_Ehdr*>(in.data());
	return resultado;
	// return *reinterpret_cast<const Elf32_Ehdr*>(in.data());
}
}