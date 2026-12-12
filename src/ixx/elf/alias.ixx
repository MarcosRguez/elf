module;
#include <cstdint>
export module elf:alias;
export {
using Elf32_Addr = uint32_t;
using Elf32_Half = uint16_t;
using Elf32_Off = uint32_t;
using Elf32_Sword = uint32_t;
using Elf32_Word = uint32_t;
}