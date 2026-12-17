module;
export module elf:sym;
import std;
import :alias;
using namespace std::literals;
export {
struct Elf32_Sym {
	Elf32_Word st_name{};
	Elf32_Addr st_value{};
	Elf32_Word st_size{};
	unsigned char st_info{};
	unsigned char st_other{};
	Elf32_Half st_shndx{};
};
struct Elf64_Sym {
	Elf64_Word st_name{};
	unsigned char st_info{};
	unsigned char st_other{};
	Elf64_Half st_shndx{};
	Elf64_Addr st_value{};
	Elf64_Xword st_size{};
};
}