// Copyright (c) 2025 Environmental Systems Research Institute, Inc.
// SPDX-License-Identifier: Apache-2.0

#include <target_model/target_model.hpp>

#include <target_model/target_data.hpp>

#include <catch2/catch_test_macros.hpp>

TEST_CASE("target_model: map_header_to_targets", "[target_model]")
{
  std::map<target_model::Target, target_model::Target_data> target_to_target_data;

  auto& liba_target_data = target_to_target_data[{"liba"}];
  liba_target_data.interface_headers = {"/some/include/liba/a.h", "/some/include/liba/b.h"};
  liba_target_data.interface_include_directories = {"/some/include"};

  auto& libb_target_data = target_to_target_data[{"libb"}];
  libb_target_data.interface_headers = {};
  libb_target_data.interface_include_directories = {"/some/include"};
  libb_target_data.interface_include_prefixes = {"libb"};

  auto& libc_target_data = target_to_target_data[{"libc"}];
  libc_target_data.interface_headers = {};
  libc_target_data.interface_include_directories = {"/some/include"};
  libc_target_data.interface_include_prefixes = {};

  auto& libd_target_data = target_to_target_data[{"libd"}];
  libd_target_data.interface_headers = {};
  libd_target_data.interface_include_directories = {"/some/include"};
  libd_target_data.interface_include_prefixes = {};

  target_model::Target_model model(std::move(target_to_target_data));

  // Can find a liba interface_header
  auto result = model.map_header_to_targets("/some/include", "liba/a.h");
  CHECK(result == std::vector<target_model::Target>{{"liba"}});

  // Can find a header in libb's prefixed include_directory
  result = model.map_header_to_targets("/some/include", "libb/b.h");
  CHECK(result == std::vector<target_model::Target>{{"libb"}});

  // But, all other headers in /some/include will be mapped to both libc and libd
  const std::vector<target_model::Target> expected{{"libc"}, {"libd"}};

  result = model.map_header_to_targets("/some/include", "c.h");
  CHECK(result == expected);

  result = model.map_header_to_targets("/some/include", "some/deep/subdirectory/c.h");
  CHECK(result == expected);

  result = model.map_header_to_targets("/some/include", "liba/not_a_liba_interface_header.h");
  CHECK(result == expected);
}
