module;
export module elf:phdr;
import std;
import :alias;
using namespace std::literals;
export {
enum struct P_TYPE : Elf32_Word {
	PT_NULL = 0,
	PT_LOAD = 1,
	PT_DYNAMIC = 2,
	PT_INTERP = 3,
	PT_NOTE = 4,
	PT_SHLIB = 5,
	PT_PHDR = 6,
	PT_LOPROC = 0x70000000,
	PT_HIPROC = 0x7FFFFFFF
};
struct Elf32_Phdr {
	P_TYPE p_type{};
	Elf32_Off p_offset{};
	Elf32_Addr p_vaddr{};
	Elf32_Addr p_paddr{};
	Elf32_Word p_filesz{};
	Elf32_Word p_memsz{};
	Elf32_Word p_flags{};
	Elf32_Word p_align{};
};
}