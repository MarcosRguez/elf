module;
export module elf:phdr;
import std;
import :alias;
import :enums;
using namespace std::literals;
export {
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