module;
export module elf:shdr;
import std;
import utils;
import :alias;
import :enums;
using namespace std::literals;
export {
struct Elf32_Shdr {
	Elf32_Word sh_name{};
	SH_TYPE sh_type{}; // Elf32_Word
	SHF sh_flags{};		 // Elf32_Word
	Elf32_Addr sh_addr{};
	Elf32_Off sh_offset{};
	Elf32_Word sh_size{};
	Elf32_Word sh_link{};
	Elf32_Word sh_info{};
	Elf32_Word sh_addralign{};
	Elf32_Word sh_entsize{};
};
constexpr void verificar(const Elf32_Shdr& elfo) {
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const Elf32_Shdr& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	return resultado;
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerShdr32(const std::span<const std::byte>& in) -> Elf32_Shdr {
	Elf32_Shdr resultado;
	return resultado;
}
struct Elf64_Shdr {
	Elf64_Word sh_name{};
	SH_TYPE sh_type{}; // Elf64_Word
	SHF sh_flags{};		 // Elf64_Xword
	Elf64_Addr sh_addr{};
	Elf64_Off sh_offset{};
	Elf64_Xword sh_size{};
	Elf64_Word sh_link{};
	Elf64_Word sh_info{};
	Elf64_Xword sh_addralign{};
	Elf64_Xword sh_entsize{};
};
constexpr void verificar(const Elf64_Shdr& elfo) {
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const Elf64_Shdr& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	return resultado;
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerShdr64(const std::span<const std::byte>& in) -> Elf64_Shdr {
	Elf64_Shdr resultado;
	resultado.sh_name = to_single<Elf64_Word>(in.subspan<0uz, 4uz>());
	resultado.sh_type = static_cast<SH_TYPE>(to_single<Elf64_Word>(in.subspan<4uz, 4uz>()));
	resultado.sh_flags = static_cast<SHF>(to_single<Elf64_Xword>(in.subspan<8uz, 8uz>()));
	resultado.sh_addr = to_single<Elf64_Addr>(in.subspan<16uz, 8uz>());
	resultado.sh_offset = to_single<Elf64_Off>(in.subspan<24uz, 8uz>());
	resultado.sh_size = to_single<Elf64_Xword>(in.subspan<32uz, 8uz>());
	resultado.sh_link = to_single<Elf64_Word>(in.subspan<40uz, 4uz>());
	resultado.sh_info = to_single<Elf64_Word>(in.subspan<44uz, 4uz>());
	resultado.sh_addralign = to_single<Elf64_Xword>(in.subspan<48uz, 8uz>());
	resultado.sh_entsize = to_single<Elf64_Xword>(in.subspan<56uz, 8uz>());
	return resultado;
}
}