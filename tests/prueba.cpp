#if __cpp_lib_modules >= 202207L
import std;
#else
	#ifdef __has_include
		#if __has_include(<cstdlib>)
			#include <cstdlib>
		#endif
		#if __has_include(<exception>)
			#include <exception>
		#endif
		#if __has_include(<iostream>)
			#include <iostream>
		#endif
		#if __has_include(<locale>)
			#include <locale>
		#endif
		#if __has_include(<ranges>)
			#include <ranges>
		#endif
		#if __has_include(<string_view>)
			#include <string_view>
		#endif
		#if __has_include(<vector>)
			#include <vector>
		#endif
	#endif
#endif
import elf;
/**
 * @brief Punto de entrada
 * @param[in] args Argumentos
 */
#if __cpp_constexpr >= 201304L
constexpr
#endif
	void
	Main(
#if __has_cpp_attribute(maybe_unused)
		[[maybe_unused]]
#endif
#if __cpp_lib_ranges >= 201911L
		const std::ranges::view auto
#else
	#if __cpp_lib_string_view >= 201606L
	const std::vector<std::string_view>
	#else
	const std::vector<std::string>
	#endif
#endif
#if __cpp_rvalue_references >= 200610L
			&&
#else
		&
#endif
				args) {
}
/**
 * @brief Punto de entrada
 * @param[in] argc Nº de argumentos
 * @param[in] argv Argumentos
 * @return Código de salida
 */
int main(const int argc, const char* const* const argv) try {
	Main(
#if __cpp_lib_ranges >= 201911L
		std::views::counted(argv, argc) | std::views::transform([](const char* const c) noexcept { return std::string_view{c}; })
#else
		{argv, argv + argc}
#endif
	);
	return EXIT_SUCCESS;
} catch (const std::exception& error) {
#if __cpp_lib_print >= 202207L
	std::println(std::cerr, "{}", error.what());
#else
	std::cerr << error.what() << std::endl;
#endif
	return EXIT_FAILURE;
} catch (...) {
#if __cpp_lib_print >= 202207L
	std::println(std::cerr, "Error desconocido");
#else
	std::cerr << "Error desconocido" << std::endl;
#endif
	return EXIT_FAILURE;
}