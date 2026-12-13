module;
export module elf:alias;
import std;
export {
// 32-Bit Data Types
using Elf32_Addr = std::uint32_t;
using Elf32_Off = std::uint32_t;
using Elf32_Half = std::uint16_t;
using Elf32_Word = std::uint32_t;
using Elf32_Sword = std::int32_t;
// unsigned char
// 64-Bit Data Types
using Elf64_Addr = std::uint64_t;
using Elf64_Off = std::uint64_t;
using Elf64_Half = std::uint16_t;
using Elf64_Word = std::uint32_t;
using Elf64_Sword = std::int32_t;
using Elf64_Xword = std::uint64_t;
using Elf64_Sxword = std::int64_t;
// unsigned char
constexpr void verificarAlias() {
	// 32-Bit Data Types
	// tamaños
	static_assert(sizeof(Elf32_Addr) == 4uz);
	static_assert(sizeof(Elf32_Off) == 4uz);
	static_assert(sizeof(Elf32_Half) == 2uz);
	static_assert(sizeof(Elf32_Word) == 4uz);
	static_assert(sizeof(Elf32_Sword) == 4uz);
	static_assert(sizeof(unsigned char) == 1uz);
	// alineaciones
	static_assert(alignof(Elf32_Addr) == 4uz);
	static_assert(alignof(Elf32_Off) == 4uz);
	static_assert(alignof(Elf32_Half) == 2uz);
	static_assert(alignof(Elf32_Word) == 4uz);
	static_assert(alignof(Elf32_Sword) == 4uz);
	static_assert(alignof(unsigned char) == 1uz);
	// signos
	static_assert(std::is_unsigned_v<Elf32_Addr>);
	static_assert(std::is_unsigned_v<Elf32_Off>);
	static_assert(std::is_unsigned_v<Elf32_Half>);
	static_assert(std::is_unsigned_v<Elf32_Word>);
	static_assert(std::is_signed_v<Elf32_Sword>);
	static_assert(std::is_unsigned_v<unsigned char>);
	// 64-Bit Data Types
	//  tamaños
	static_assert(sizeof(Elf64_Addr) == 8uz);
	static_assert(sizeof(Elf64_Off) == 8uz);
	static_assert(sizeof(Elf64_Half) == 2uz);
	static_assert(sizeof(Elf64_Word) == 4uz);
	static_assert(sizeof(Elf64_Sword) == 4uz);
	static_assert(sizeof(Elf64_Xword) == 8uz);
	static_assert(sizeof(Elf64_Sxword) == 8uz);
	static_assert(sizeof(unsigned char) == 1uz);
	// alineaciones
	static_assert(alignof(Elf64_Addr) == 8uz);
	static_assert(alignof(Elf64_Off) == 8uz);
	static_assert(alignof(Elf64_Half) == 2uz);
	static_assert(alignof(Elf64_Word) == 4uz);
	static_assert(alignof(Elf64_Sword) == 4uz);
	static_assert(alignof(Elf64_Xword) == 8uz);
	static_assert(alignof(Elf64_Sxword) == 8uz);
	static_assert(alignof(unsigned char) == 1uz);
	// signos
	static_assert(std::is_unsigned_v<Elf64_Addr>);
	static_assert(std::is_unsigned_v<Elf64_Off>);
	static_assert(std::is_unsigned_v<Elf64_Half>);
	static_assert(std::is_unsigned_v<Elf64_Word>);
	static_assert(std::is_signed_v<Elf64_Sword>);
	static_assert(std::is_unsigned_v<Elf64_Xword>);
	static_assert(std::is_signed_v<Elf64_Sxword>);
	static_assert(std::is_unsigned_v<unsigned char>);
}
}