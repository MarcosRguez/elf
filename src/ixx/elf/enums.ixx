module;
export module elf:enums;
import std;
import :alias;
using namespace std::literals;
export {
enum struct E_TYPE {
	ET_NONE = 0,				// No file type
	ET_REL = 1,					// Relocatable file
	ET_EXEC = 2,				// Executable file
	ET_DYN = 3,					// Shared object file
	ET_CORE = 4,				// Core file
	ET_LOOS = 0xFE00,		// Operating system-specific
	ET_HIOS = 0xFEFF,		// Operating system-specific
	ET_LOPROC = 0xFF00, // Processor-specific
	ET_HIPROC = 0xFFFF	// Processor-specific
};
enum struct E_MACHINE {
	ET_NONE = 0,				 // No machine
	EM_M32 = 1,					 // AT&T WE 32100
	EM_SPARC = 2,				 // SPARC
	EM_386 = 3,					 // Intel Architecture
	EM_68K = 4,					 // Motorola 68000
	EM_88K = 5,					 // Motorola 88000
	EM_860 = 7,					 // Intel 80860
	EM_MIPS = 8,				 // MIPS RS3000 Big-Endian
	EM_MIPS_RS4_BE = 10, // MIPS RS4000 Big-Endian
	EM_X86_64 = 62			 // AMD x86-64 architecture
											 //  RESERVED //Reserved for future use
};
enum struct E_VERSION {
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
	EI_OSABI = 7,
	EI_ABIVERSION = 8,
	EI_PAD = 9,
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
enum struct SpecialSectionIndexes {
	SHN_UNDEF = 0,
	SHN_LORESERVE = 0xFF00,
	SHN_LOPROC = 0xFF00,
	SHN_HIPROC = 0xFF1F,
	SHN_LOOS = 0xFF20,
	SHN_HIOS = 0xFF3F,
	SHN_ABS = 0xFFF1,
	SHN_COMMON = 0xFFF2,
	SHN_XINDEX = 0xFFFF,
	SHN_HIRESERVE = 0xFFFF
};
enum struct SH_TYPE : Elf32_Word {
	SHT_NULL = 0,
	SHT_PROGBITS = 1,
	SHT_SYMTAB = 2,
	SHT_STRTAB = 3,
	SHT_RELA = 4,
	SHT_HASH = 5,
	SHT_DYNAMIC = 6,
	SHT_NOTE = 7,
	SHT_NOBITS = 8,
	SHT_REL = 9,
	SHT_SHLIB = 10,
	SHT_DYNSYM = 11,
	SHT_INIT_ARRAY = 14,
	SHT_FINI_ARRAY = 15,
	SHT_PREINIT_ARRAY = 16,
	SHT_GROUP = 17,
	SHT_SYMTAB_SHNDX = 18,
	SHT_LOOS = 0x60000000,
	SHT_HIOS = 0x6FFFFFFF,
	SHT_LOPROC = 0x70000000,
	SHT_HIPROC = 0x7FFFFFFF,
	SHT_LOUSER = 0x80000000,
	SHT_HIUSER = 0xFFFFFFFF
};
enum struct P_TYPE {
	PT_NULL = 0,
	PT_LOAD = 1,
	PT_DYNAMIC = 2,
	PT_INTERP = 3,
	PT_NOTE = 4,
	PT_SHLIB = 5,
	PT_PHDR = 6,
	PT_TLS = 7,
	PT_LOOS = 0x60000000,
	PT_HIOS = 0x6FFFFFFF,
	PT_LOPROC = 0x70000000,
	PT_HIPROC = 0x7FFFFFFF
};
}