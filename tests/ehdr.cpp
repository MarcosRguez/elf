#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.hpp>
import std;
import elf;
import utils;
using namespace std::literals;
TEST_CASE("") {
	std::filesystem::current_path(CMAKE_SOURCE_DIR);
}
TEST_CASE("e_ident") {
	const auto fichero{CargarFichero<std::vector<std::byte>>("build/libstd.so")};
	const auto ident{std::span{fichero.cbegin(), std::to_underlying(IdentificationIndexes::EI_NIDENT)}};
	const auto cosa{leerEIdent(ident)};
	CHECK_NOTHROW(verificar(cosa));
	CHECK(to_vector<decltype(ident)::value_type>(ident) == serializar(cosa));
}
TEST_CASE("ehdr") {
	const auto fichero{CargarFichero<std::vector<std::byte>>("build/libstd.so")};
	const auto cosa{leerEhdr(fichero)};
	CHECK_NOTHROW(cosa.visit([](const auto& elfo) { verificar(elfo); }));
	CHECK(
		to_vector<decltype(fichero)::value_type>(std::span{fichero.data(), cosa.visit([](const auto& a) { return a.e_ehsize; })}) ==
		cosa.visit([](const auto& a) { return serializar(a); }));
}