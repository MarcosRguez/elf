module;
// #include <elf.h>
#include <cassert>
export module elf;
export import :alias;
export import :ehdr;
export import :endian;
export import :enums;
export import :phdr;
export import :shdr;
export import :sym;
export {
struct Elf32 {
	Elf32_Ehdr header;
	std::vector<Elf32_Shdr> section;
	// Elf32_Phdr program;
};
constexpr void verificar(const Elf32& elfo) {
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const Elf32& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	return resultado;
}
struct Elf64 {
	Elf64_Ehdr header;
	std::vector<Elf64_Shdr> section;
	// Elf32_Phdr program;
};
constexpr void verificar(const Elf64& elfo) {
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto serializar(const Elf64& elfo) -> std::vector<std::byte> {
	std::vector<std::byte> resultado;
	return resultado;
}
#if __has_cpp_attribute(nodiscard)
[[nodiscard]]
#endif
constexpr auto leerElf(const std::span<const std::byte>& in) -> std::variant<Elf32, Elf64> {
	std::variant<Elf32, Elf64> resultado;
	const auto ehdr{leerEhdr(in)};
	if (std::holds_alternative<Elf32_Ehdr>(ehdr)) {
		throw std::runtime_error{"sin implementar"};
	} else if (std::holds_alternative<Elf64_Ehdr>(ehdr)) {
		const auto ehdr64{std::get<Elf64_Ehdr>(ehdr)};
		Elf64 resultado1;
		resultado1.header = ehdr64;
		for (auto i{0uz}; i < ehdr64.e_shnum; i++) {
			resultado1.section.push_back(leerShdr64(in.subspan(ehdr64.e_shoff + i * ehdr64.e_shentsize, ehdr64.e_shentsize)));
		}
		assert(resultado1.section.size() == ehdr64.e_shnum);
		resultado = resultado1;
	} else {
		throw std::runtime_error{"mal"};
	}
	return resultado;
}
}