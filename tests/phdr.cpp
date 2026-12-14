#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.hpp>
import std;
import elf;
import utils;
using namespace std::literals;
TEST_CASE("") {
	std::filesystem::current_path(CMAKE_SOURCE_DIR);
}