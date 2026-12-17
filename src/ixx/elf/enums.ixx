/**
 * @brief
 * No debemos fijar los tipos subyacentes para satisfacer la abi, en vez de eso convertiremos los valores y especificaremos el tipo subyacente sólo cuando los valores se salgan de rango
 */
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
enum struct P_FLAGS : std::uint32_t {
	PF_X = 0x1,							 // Execute
	PF_W = 0x2,							 // Write
	PF_R = 0x4,							 // Read
	PF_MASKOS = 0x0FF00000,	 // Unspecified
	PF_MASKPROC = 0xF0000000 // Unspecified
};
enum struct SHF : std::uint32_t {
	SHF_WRITE = 0x1,
	SHF_ALLOC = 0x2,
	SHF_EXECINSTR = 0x4,
	SHF_MERGE = 0x10,
	SHF_STRINGS = 0x20,
	SHF_INFO_LINK = 0x40,
	SHF_LINK_ORDER = 0x80,
	SHF_OS_NONCONFORMING = 0x100,
	SHF_GROUP = 0x200,
	SHF_TLS = 0x400,
	SHF_COMPRESSED = 0x800,
	SHF_MASKOS = 0x0FF00000,
	SHF_MASKPROC = 0xF0000000
};
enum struct SymbolBinding {
	STB_LOCAL = 0,
	STB_GLOBAL = 1,
	STB_WEAK = 2,
	STB_LOOS = 10,
	STB_HIOS = 12,
	STB_LOPROC = 13,
	STB_HIPROC = 15
};
enum struct SymbolType {
	STT_NOTYPE = 0,
	STT_OBJECT = 1,
	STT_FUNC = 2,
	STT_SECTION = 3,
	STT_FILE = 4,
	STT_COMMON = 5,
	STT_TLS = 6,
	STT_LOOS = 10,
	STT_HIOS = 12,
	STT_LOPROC = 13,
	STT_HIPROC = 15
};
enum struct SymbolVisibility {
	STV_DEFAULT = 0,
	STV_INTERNAL = 1,
	STV_HIDDEN = 2,
	STV_PROTECTED = 3
};
}