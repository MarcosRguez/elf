module;
export module elf:shdr;
import std;
import :alias;
using namespace std::literals;
export {
enum struct SpecialSectionIndexes {
	SHN_UNDEF = 0,
	SHN_LORESERVE = 0xFF00,
	SHN_LOPROC = 0xFF00,
	SHN_HIPROC = 0xFF1F,
	SHN_ABS = 0xFFF1,
	SHN_COMMON = 0xFFF2,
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
	SHT_LOPROC = 0x70000000,
	SHT_HIPROC = 0x7FFFFFFF,
	SHT_LOUSER = 0x80000000,
	SHT_HIUSER = 0xFFFFFFFF
};
struct Elf32_Shdr {
	Elf32_Word sh_name{};
	SH_TYPE sh_type{};
	Elf32_Word sh_flags{};
	Elf32_Addr sh_addr{};
	Elf32_Off sh_offset{};
	Elf32_Word sh_size{};
	Elf32_Word sh_link{};
	Elf32_Word sh_info{};
	Elf32_Word sh_addralign{};
	Elf32_Word sh_entsize{};
};
}