module;
export module elf:shdr;
import std;
import :alias;
import :enums;
using namespace std::literals;
export {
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