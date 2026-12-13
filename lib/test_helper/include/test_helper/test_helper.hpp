// Copyright (c) 2025 Environmental Systems Research Institute, Inc.
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <catch2/catch_tostring.hpp>

#include <format>

namespace Catch
{
template <typename T>
struct StringMaker<T, std::enable_if_t<std::formattable<T, char> && !Catch::is_range<T>::value>>
{
  static std::string convert(const T& value)
  {
    return std::format("{}", value);
  }
};
} // namespace Catch
