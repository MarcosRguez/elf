#include <cstdlib>
import std;
import elf;
import utils;
/**
 * @brief Punto de entrada
 * @param[in] args Argumentos
 */
#if __cpp_constexpr >= 201304l
constexpr
#endif
	void
	Main(
#if __has_cpp_attribute(maybe_unused)
		[[maybe_unused]]
#endif
#if __cpp_lib_ranges >= 201911l
		const std::ranges::view auto
#else
	#if __cpp_lib_string_view >= 201606l
	const std::vector<std::string_view>
	#else
	const std::vector<std::string>
	#endif
#endif
#if __cpp_rvalue_references >= 200610l
			&&
#else
		&
#endif
				args) {
	std::filesystem::current_path(CMAKE_SOURCE_DIR);
	const auto fichero{CargarFichero<std::vector<std::byte>>("build/libstd.so")};
	const auto elfh{serializar(leerEhdr(fichero).e_ident)};
}
/**
 * @brief Punto de entradaninja -C build -t query src/CMakeFiles/elf.dir/elf-header.gcm
 * @param[in] argc Nº de argumentos
 * @param[in] argv Argumentos
 * @return Código de salida
 */
int main(const int argc, const char* const* const argv) try {
	Main(
#if __cpp_lib_ranges >= 201911l
		std::views::counted(argv, argc) | std::views::transform([](const char* const c) noexcept { return std::string_view{c}; })
#else
		{argv, argv + argc}
#endif
	);
	return EXIT_SUCCESS;
} catch (const std::exception& error) {
#if __cpp_lib_print >= 202207l
	std::println(std::cerr, "{}", error.what());
#else
	std::cerr << error.what() << std::endl;
#endif
	return EXIT_FAILURE;
} catch (...) {
#if __cpp_lib_print >= 202207l
	std::println(std::cerr, "Error desconocido");
#else
	std::cerr << "Error desconocido" << std::endl;
#endif
	return EXIT_FAILURE;
}