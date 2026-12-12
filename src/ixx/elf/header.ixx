module;
export module elf:header;
import std;
import utils;
import :alias;
using namespace std::literals;
export {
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
enum struct Version : Elf32_Word {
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
struct Elf32_Ehdr {
	std::array<unsigned char, std::to_underlying(IdentificationIndexes::EI_NIDENT)> e_ident{}; // figura 1-4
	ObjectFileType e_type{};
	Machine e_machine{};
	Version e_version{};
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
#define asignar(x, y) x = to_single<std::remove_cvref_t<decltype(x)>>(y)
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerHeader(const std::span<const std::byte>& in) -> Elf32_Ehdr {
	// Elf32_Ehdr resultado;
	// resultado.e_ident = to_array<unsigned char>(in.subspan<0uz, std::to_underlying(IdentificationIndexes::EI_NIDENT)>());
	// // asignar(resultado.e_ident, in.subspan(0uz, std::to_underlying(IdentificationIndexes::EI_NIDENT)));
	// // asignar(resultado.e_ident, (in.subspan<0uz, std::to_underlying(IdentificationIndexes::EI_NIDENT)>()));
	// asignar(resultado.e_machine, (in.subspan<std::to_underlying(IdentificationIndexes::EI_NIDENT), sizeof(resultado.e_machine)>()));
	// resultado = *reinterpret_cast<const Elf32_Ehdr*>(in.data());
	// return resultado;
	return *reinterpret_cast<const Elf32_Ehdr*>(in.data());
}
}