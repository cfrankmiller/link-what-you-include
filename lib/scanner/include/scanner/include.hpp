// Copyright (c) 2025 Environmental Systems Research Institute, Inc.
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <cstdint>
#include <filesystem>
#include <format>
#include <string>
#include <vector>

namespace scanner
{
struct Source_line
{
  std::filesystem::path source;
  uint32_t line{0};

  bool operator==(const Source_line&) const = default;
};

struct Include
{
  std::filesystem::path path;
  std::vector<Source_line> include_chain;

  bool operator==(const Include&) const = default;
};
} // namespace scanner

template <>
struct std::formatter<scanner::Source_line> : std::formatter<std::string>
{
  template <typename FormatContext>
  auto format(const scanner::Source_line& sl, FormatContext& ctx) const
  {
    return std::formatter<std::string>::format(std::format("{}:{}", sl.source.string(), sl.line),
                                               ctx);
  }
};
