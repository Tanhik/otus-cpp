#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

struct ip_filter
{
    std::array<std::uint8_t, 4> bytes;
};

std::vector<std::string> split(const std::string &str, char d);
void print_ip(const ip_filter &ip);
void print_ips(
    const std::vector<ip_filter> &ips,
    const std::function<bool(const ip_filter &)> &matches);

template <std::size_t PrefixSize>
void print_ips_by_prefix(
    const std::vector<ip_filter> &ips,
    const std::array<std::uint8_t, PrefixSize> &prefix);
