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
#define ELF32_ST_BIND(i)		((i) >> 4)
#define ELF32_ST_TYPE(i)		((i) & 0xF)
#define ELF32_ST_INFO(b, t) (((b) << 4) + ((t) & 0xF))
}