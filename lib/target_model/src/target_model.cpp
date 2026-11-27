// Copyright (c) 2025 Environmental Systems Research Institute, Inc.
// SPDX-License-Identifier: Apache-2.0

#include <target_model/target_model.hpp>

#include <target_model/target.hpp>
#include <target_model/target_data.hpp>
#include <util/utils.hpp>

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <filesystem>
#include <flat_map>
#include <functional>
#include <iterator>
#include <map>
#include <optional>
#include <unordered_set>
#include <utility>
#include <vector>

namespace target_model
{
Target_model::Target_model(std::map<Target, Target_data> target_to_target_data)
: target_to_target_data_(std::sorted_unique, // NOLINT(misc-include-cleaner) false error
                         std::make_move_iterator(target_to_target_data.begin()),
                         std::make_move_iterator(target_to_target_data.end()))
{
  for (size_t i = 0, iend = target_to_target_data_.keys().size(); i < iend; ++i)
  {
    const Target_data& target_data = target_to_target_data_.values()[i];
    for (const auto& header : target_data.interface_headers)
    {
      header_to_index_.emplace_back(header, i);
    }
    for (const auto& directory : target_data.interface_include_directories)
    {
      directory_to_index_.emplace_back(directory, i);
    }
  }
  std::ranges::sort(header_to_index_);
  std::ranges::sort(directory_to_index_);
}

std::optional<std::reference_wrapper<const Target_data>> Target_model::get_target_data(
  const Target& target) const
{
  if (auto it = target_to_target_data_.find(target); it != target_to_target_data_.end())
  {
    return std::ref(it->second);
  }

  return {};
}

std::vector<Target> Target_model::map_header_to_targets(const std::filesystem::path& directory,
                                                        const std::filesystem::path& path) const
{
  std::vector<Target> result;

  // First: Look for targets with a matching interface header
  const auto header = directory / path;
  auto header_rng = std::ranges::equal_range(header_to_index_,
                                             std::make_pair(header, 0),
                                             [](const auto& lhs, const auto& rhs)
                                             {
                                               return lhs.first < rhs.first;
                                             });
  for (const auto& e : header_rng)
  {
    result.push_back(target_to_target_data_.keys()[e.second]);
  }
  if (!result.empty())
  {
    return result;
  }

  // Second: Look for targets with a matching interface include directory + interface include prefix
  //         Ignoring targets with explicit interface headers
  auto directory_rng = std::ranges::equal_range(directory_to_index_,
                                                std::make_pair(directory, 0),
                                                [](const auto& lhs, const auto& rhs)
                                                {
                                                  return lhs.first < rhs.first;
                                                });
  for (const auto& e : directory_rng)
  {
    const auto index = e.second;
    const auto& target_data = target_to_target_data_.values()[index];
    if (!target_data.interface_headers.empty())
    {
      continue;
    }
    for (const auto& prefix : target_data.interface_include_prefixes)
    {
      const auto prefixed_dir = std::filesystem::path{directory} /
                                std::filesystem::path{prefix};
      if (util::is_in_directory(prefixed_dir, header))
      {
        result.push_back(target_to_target_data_.keys()[index]);
      }
    }
  }
  if (!result.empty())
  {
    return result;
  }

  // Third: Look for targets with a matching interface include directory
  //        Ignoring targets with explicit interface headers or an interface include prefix
  for (const auto& e : directory_rng)
  {
    const auto index = e.second;
    const auto& target_data = target_to_target_data_.values()[index];
    if (!target_data.interface_headers.empty() ||
        !target_data.interface_include_prefixes.empty())
    {
      continue;
    }
    result.push_back(target_to_target_data_.keys()[index]);
  }

  return result;
}

void Target_model::for_each_target(
  const std::function<void(const Target&, const Target_data&)>& visitor) const
{
  for (const auto& [target, data] : target_to_target_data_)
  {
    visitor(target, data);
  }
}

Target_model Target_model::create_pruned(const std::vector<Target>& targets) const
{
  std::map<Target, Target_data> pruned_target_to_target_data;

  std::vector<Target> stack = targets;
  while (!stack.empty())
  {
    auto target = stack.back();
    stack.pop_back();

    if (0 < pruned_target_to_target_data.count(target))
    {
      continue;
    }

    if (auto target_data = get_target_data(target))
    {
      pruned_target_to_target_data.emplace(target, *target_data);
      for (const auto& dep : target_data->get().dependencies)
      {
        stack.push_back(dep);
      }
    }
  }

  return Target_model{std::move(pruned_target_to_target_data)};
}

} // namespace target_model
