module;
export module elf:alias;
import std;
export {
using Elf32_Addr = std::uint32_t;
using Elf32_Half = std::uint16_t;
using Elf32_Off = std::uint32_t;
using Elf32_Sword = std::int32_t;
using Elf32_Word = std::uint32_t;
// unsigned char
constexpr void verificarAlias() {
	// tamaños
	static_assert(sizeof(Elf32_Addr) == 4uz);
	static_assert(sizeof(Elf32_Half) == 2uz);
	static_assert(sizeof(Elf32_Off) == 4uz);
	static_assert(sizeof(Elf32_Sword) == 4uz);
	static_assert(sizeof(Elf32_Word) == 4uz);
	static_assert(sizeof(unsigned char) == 1uz);
	// alineaciones
	static_assert(alignof(Elf32_Addr) == 4uz);
	static_assert(alignof(Elf32_Half) == 2uz);
	static_assert(alignof(Elf32_Off) == 4uz);
	static_assert(alignof(Elf32_Sword) == 4uz);
	static_assert(alignof(Elf32_Word) == 4uz);
	static_assert(alignof(unsigned char) == 1uz);
	// signos
	static_assert(std::is_unsigned_v<Elf32_Addr>);
	static_assert(std::is_unsigned_v<Elf32_Half>);
	static_assert(std::is_unsigned_v<Elf32_Off>);
	static_assert(std::is_signed_v<Elf32_Sword>);
	static_assert(std::is_unsigned_v<Elf32_Word>);
	static_assert(std::is_unsigned_v<unsigned char>);
}
}