#include "ip_filter.h"

#include <algorithm>
#include <functional>
#include <iostream>

std::vector<std::string> split(const std::string &str, char d)
{
    std::vector<std::string> r;

    std::string::size_type start = 0;
    std::string::size_type stop = str.find_first_of(d);
    while (stop != std::string::npos)
    {
        r.push_back(str.substr(start, stop - start));

        start = stop + 1;
        stop = str.find_first_of(d, start);
    }

    r.push_back(str.substr(start));

    return r;
}

void print_ip(const ip_filter &ip)
{
    std::cout << static_cast<int>(ip.bytes[0]) << '.'
              << static_cast<int>(ip.bytes[1]) << '.'
              << static_cast<int>(ip.bytes[2]) << '.'
              << static_cast<int>(ip.bytes[3]) << '\n';
}

void print_ips(
    const std::vector<ip_filter> &ips,
    const std::function<bool(const ip_filter &)> &matches)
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

    auto ip_before_prefix = [](const ip_filter &ip, const auto &value) {
        return std::lexicographical_compare(
            ip.bytes.begin(), ip.bytes.begin() + PrefixSize,
            value.begin(), value.end(),
            std::greater<std::uint8_t>{});
    };
    auto prefix_before_ip = [](const auto &value, const ip_filter &ip) {
        return std::lexicographical_compare(
            value.begin(), value.end(),
            ip.bytes.begin(), ip.bytes.begin() + PrefixSize,
            std::greater<std::uint8_t>{}
        );
    };

    auto first = std::lower_bound(ips.begin(), ips.end(), prefix, ip_before_prefix);

    auto last = std::upper_bound(first, ips.end(), prefix, prefix_before_ip);

    for (auto it = first; it != last; ++it)
    {
        print_ip(*it);
    }
}

template void print_ips_by_prefix<1>(
    const std::vector<ip_filter> &,
    const std::array<std::uint8_t, 1> &);
template void print_ips_by_prefix<2>(
    const std::vector<ip_filter> &,
    const std::array<std::uint8_t, 2> &);
template void print_ips_by_prefix<3>(
    const std::vector<ip_filter> &,
    const std::array<std::uint8_t, 3> &);
template void print_ips_by_prefix<4>(
    const std::vector<ip_filter> &,
    const std::array<std::uint8_t, 4> &);
