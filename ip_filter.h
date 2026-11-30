#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct ip_filter
{
    std::array<std::uint8_t, 4> bytes;
};

std::vector<std::string> split(const std::string &str, char d);

inline void print_ip(const ip_filter &ip)
{
    std::cout << static_cast<int>(ip.bytes[0]) << '.'
              << static_cast<int>(ip.bytes[1]) << '.'
              << static_cast<int>(ip.bytes[2]) << '.'
              << static_cast<int>(ip.bytes[3]) << '\n';
}

template <typename Predicate>
void print_ips(const std::vector<ip_filter> &ips, Predicate matches)
{
    for (const auto &ip : ips)
    {
        if (matches(ip))
        {
            print_ip(ip);
        }
    }
}

template <std::size_t PrefixSize>
void print_ips_by_prefix(
    const std::vector<ip_filter> &ips,
    const std::array<std::uint8_t, PrefixSize> &prefix)
{
    static_assert(PrefixSize > 0 && PrefixSize <= 4,
                  "IP prefix must contain between 1 and 4 octets");

    const auto compare_prefix = [&prefix](const ip_filter &ip) {
        for (std::size_t i = 0; i < PrefixSize; ++i)
        {
            if (ip.bytes[i] != prefix[i])
            {
                return ip.bytes[i] > prefix[i] ? 1 : -1;
            }
        }
        return 0;
    };

    // The input must be sorted lexicographically in descending order.
    std::size_t first = 0;
    std::size_t last = ips.size();
    while (first < last)
    {
        const std::size_t middle = first + (last - first) / 2;
        if (compare_prefix(ips[middle]) > 0)
        {
            first = middle + 1;
        }
        else
        {
            last = middle;
        }
    }

    const std::size_t range_begin = first;
    last = ips.size();
    while (first < last)
    {
        const std::size_t middle = first + (last - first) / 2;
        if (compare_prefix(ips[middle]) >= 0)
        {
            first = middle + 1;
        }
        else
        {
            last = middle;
        }
    }

    for (std::size_t i = range_begin; i < first; ++i)
    {
        print_ip(ips[i]);
    }
}
