module;
export module elf:phdr;
import std;
import utils;
import :alias;
import :enums;
import :ehdr;
using namespace std::literals;
export {
struct Elf32_Phdr {
	P_TYPE p_type{}; // Elf32_Word
	Elf32_Off p_offset{};
	Elf32_Addr p_vaddr{};
	Elf32_Addr p_paddr{};
	Elf32_Word p_filesz{};
	Elf32_Word p_memsz{};
	P_FLAGS p_flags{}; // Elf32_Word
	Elf32_Word p_align{};
};
constexpr void verificar(const Elf32_Phdr& elfo) {
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const Elf32_Phdr& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	return resultado;
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerPhdr32(const std::span<const std::byte>& in) -> Elf32_Phdr {
	Elf32_Phdr resultado;
	return resultado;
}
struct Elf64_Phdr {
	P_TYPE p_type{};	 // Elf64_Word
	P_FLAGS p_flags{}; // Elf64_Word
	Elf64_Off p_offset{};
	Elf64_Addr p_vaddr{};
	Elf64_Addr p_paddr{};
	Elf64_Xword p_filesz{};
	Elf64_Xword p_memsz{};
	Elf64_Xword p_align{};
};
constexpr void verificar(const Elf64_Phdr& elfo) {
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const Elf64_Phdr& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	return resultado;
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerPhdr64(const std::span<const std::byte>& in, const EI_DATA& endian) -> Elf64_Phdr {
	Elf64_Phdr resultado;
	resultado.p_type = static_cast<P_TYPE>(elftoh(to_single<Elf64_Word>(in.subspan<0uz, sizeof(Elf64_Word)>()), endian));
	resultado.p_flags = static_cast<P_FLAGS>(elftoh(to_single<Elf64_Word>(in.subspan<4uz, sizeof(Elf64_Word)>()), endian));
	resultado.p_offset = elftoh(to_single<Elf64_Off>(in.subspan<8uz, sizeof(Elf64_Off)>()), endian);
	resultado.p_vaddr = elftoh(to_single<Elf64_Addr>(in.subspan<16uz, sizeof(Elf64_Addr)>()), endian);
	resultado.p_paddr = elftoh(to_single<Elf64_Addr>(in.subspan<24uz, sizeof(Elf64_Addr)>()), endian);
	resultado.p_filesz = elftoh(to_single<Elf64_Xword>(in.subspan<32uz, sizeof(Elf64_Xword)>()), endian);
	resultado.p_memsz = elftoh(to_single<Elf64_Xword>(in.subspan<40uz, sizeof(Elf64_Xword)>()), endian);
	resultado.p_align = elftoh(to_single<Elf64_Xword>(in.subspan<48uz, sizeof(Elf64_Xword)>()), endian);
	return resultado;
}
}