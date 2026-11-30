#include <algorithm>
#include <iostream>
#include <vector>

#include "ip_filter.h"
int main(int, char **)
{
    std::string str_file;
    std::vector<std::string> str_ip; // строка с ip
    std::vector<ip_filter> ip_pool;
    while (std::getline(std::cin, str_file))
    {
        std::vector<std::string> str;
        str = split(str_file, '\t'); // 76.221.68.186      2       0end
        str_ip = split(str[0], '.');
        if (str_ip.size() != 4)
        {
            std::cerr << "неверный формат ip адреса" << std::endl;
            return 1;
        }
        ip_filter ip{};
        bool valid = true;
        for (size_t i = 0; i < ip.bytes.size(); ++i)
        {
            const int value = std::stoi(str_ip[i]);
            if (value < 0 || value > 255)
            {
                valid = false;
                break;
            }
            ip.bytes[i] = static_cast<std::uint8_t>(value);
        }
        if (!valid)
        {
            std::cerr << "неверный формат ip адреса" << std::endl;
            return 1;
        }
        ip_pool.push_back(ip);
    }

    std::sort(ip_pool.begin(), ip_pool.end(),
              [](const ip_filter &left, const ip_filter &right)
              {
                  return left.bytes > right.bytes;
              });
    print_ips(ip_pool, [](const ip_filter &)
              { return true; }); // все
    print_ips_by_prefix(ip_pool, std::array<std::uint8_t, 1>{{1}});
    print_ips_by_prefix(ip_pool, std::array<std::uint8_t, 2>{{46, 70}});

    print_ips(ip_pool, [](const ip_filter &ip)
              { return std::any_of(ip.bytes.begin(), ip.bytes.end(),
                                   [](std::uint8_t byte)
                                   { return byte == 46; }); });
    return 0;
}
