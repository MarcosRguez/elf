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
struct Elf64_Phdr {
	P_TYPE p_type{};
	Elf64_Word p_flags{};
	Elf64_Off p_offset{};
	Elf64_Addr p_vaddr{};
	Elf64_Addr p_paddr{};
	Elf64_Xword p_filesz{};
	Elf64_Xword p_memsz{};
	Elf64_Xword p_align{};
};
}