#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <functional>
#include <string_view>

namespace binary {

void expectMagic(std::ifstream& input, std::string_view magic);
void expectSize(std::ifstream& input, std::uint64_t remaining);
std::uint64_t readUnsigned(std::istream& input, unsigned bytes);
void writeUnsigned(std::ostream& output, std::uint64_t value, unsigned bytes);
void writeFile(const std::filesystem::path& path,
               const std::function<void(std::ostream&)>& write);

}  // namespace binary
