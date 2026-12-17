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
	std::vector<std::tuple<Elf32_Shdr, std::vector<std::byte>>> section;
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
	std::vector<std::string> stringtable;
	std::vector<Elf64_Phdr> program;
	std::vector<std::tuple<Elf64_Shdr, std::vector<std::byte>>> section;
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
		// program headers
		for (auto i{0uz}; i < ehdr64.e_phnum; i++) {
			resultado1.program.push_back(leerPhdr64(in.subspan(ehdr64.e_phoff + i * ehdr64.e_phentsize, ehdr64.e_phentsize), ehdr64.e_ident.ei_data));
		}
		// section headers
		for (auto i{0uz}; i < ehdr64.e_shnum; i++) {
			std::tuple<Elf64_Shdr, std::vector<std::byte>> cosa;
			std::get<Elf64_Shdr>(cosa) = leerShdr64(in.subspan(ehdr64.e_shoff + i * ehdr64.e_shentsize, ehdr64.e_shentsize));
			std::get<std::vector<std::byte>>(cosa) = to_vector<std::byte>(in.subspan(std::get<Elf64_Shdr>(cosa).sh_offset, std::get<Elf64_Shdr>(cosa).sh_size));
			resultado1.section.push_back(cosa);
		}
		// establecer stringtable, probablemente se pueda hacer genérico
		const auto& shstr{resultado1.section.at(ehdr64.e_shstrndx)};
		assert(std::get<Elf64_Shdr>(shstr).sh_type == SH_TYPE::SHT_STRTAB);
		for (auto i{0uz}; i < std::get<std::vector<std::byte>>(shstr).size(); i++) {
			resultado1.stringtable.push_back(std::string(reinterpret_cast<const char*>(std::get<std::vector<std::byte>>(shstr).data()) + i));
			i += resultado1.stringtable.back().size();
		}
		resultado = resultado1;
	} else {
		throw std::runtime_error{"mal"};
	}
	return resultado;
}
}