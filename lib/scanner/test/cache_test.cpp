// Copyright (c) 2025 Environmental Systems Research Institute, Inc.
// SPDX-License-Identifier: Apache-2.0

#include <src/cache.hpp>

#include <util/file_hasher.hpp>
#include <util/key_value_store.hpp>

#include <catch2/catch_test_macros.hpp>

class Fake_key_value_store : public util::Key_value_store
{
public:
  [[nodiscard]] std::expected<std::vector<std::byte>, std::string> read(
    util::Hash_value key) const override
  {
    static_cast<void>(key);
    return std::unexpected("");
  }

  std::expected<void, std::string> write(util::Hash_value key,
                                         std::span<const std::byte> value) override
  {
    static_cast<void>(key);
    static_cast<void>(value);
    return std::unexpected("");
  }
};

class Fake_file_hasher : public util::File_hasher
{
public:
  [[nodiscard]] std::optional<util::Hash_value> hash_of(const std::filesystem::path& file) const override
  {
    static_cast<void>(file);
    return std::nullopt;
  }
};

TEST_CASE("scanner: Cache", "[scanner]")
{
  auto store = std::make_unique<Fake_key_value_store>();
  auto file_hasher = std::make_unique<Fake_file_hasher>();

  scanner::Cache cache(std::move(store), std::move(file_hasher));
}
