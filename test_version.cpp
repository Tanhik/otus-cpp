#define BOOST_TEST_MODULE ip_filter_tests

#include "ip_filter.h"

#include <boost/test/unit_test.hpp>
#include <sstream>

BOOST_AUTO_TEST_SUITE(ip_filter_tests)

BOOST_AUTO_TEST_CASE(split_string) {
    const auto result = split("11.22.33.44\t1\t0", '\t');

    BOOST_REQUIRE_EQUAL(result.size(), 3);
    BOOST_CHECK_EQUAL(result[0], "11.22.33.44");
    BOOST_CHECK_EQUAL(result[1], "1");
    BOOST_CHECK_EQUAL(result[2], "0");
}

BOOST_AUTO_TEST_CASE(split_address) {
    const auto result = split("11.22.33.44", '.');

    BOOST_REQUIRE_EQUAL(result.size(), 4);
    BOOST_CHECK_EQUAL(result[0], "11");
    BOOST_CHECK_EQUAL(result[1], "22");
    BOOST_CHECK_EQUAL(result[2], "33");
    BOOST_CHECK_EQUAL(result[3], "44");
}

BOOST_AUTO_TEST_CASE(print_matching_ips) {
    const std::vector<ip_filter> ips{
        {std::array<std::uint8_t, 4>{{1, 2, 3, 4}}},
        {std::array<std::uint8_t, 4>{{46, 70, 1, 2}}},
        {std::array<std::uint8_t, 4>{{46, 100, 46, 1}}},
    };

    std::ostringstream output;
    std::streambuf *old_output = std::cout.rdbuf(output.rdbuf());
    print_ips(ips, [](const ip_filter &ip) {
        return std::any_of(ip.bytes.begin(), ip.bytes.end(),
                           [](std::uint8_t byte) {
                               return byte == 46;
                           });
    });
    std::cout.rdbuf(old_output);

    BOOST_CHECK_EQUAL(output.str(), "46.70.1.2\n46.100.46.1\n");
}

BOOST_AUTO_TEST_CASE(print_matching_ip_prefix) {
    const std::vector<ip_filter> ips{
        {std::array<std::uint8_t, 4>{{46, 71, 0, 1}}},
        {std::array<std::uint8_t, 4>{{46, 70, 9, 8}}},
        {std::array<std::uint8_t, 4>{{46, 70, 1, 2}}},
        {std::array<std::uint8_t, 4>{{1, 2, 3, 4}}},
    };

    std::ostringstream output;
    std::streambuf *old_output = std::cout.rdbuf(output.rdbuf());
    print_ips_by_prefix(ips, std::array<std::uint8_t, 2>{{46, 70}});
    std::cout.rdbuf(old_output);

    BOOST_CHECK_EQUAL(output.str(), "46.70.9.8\n46.70.1.2\n");
}

BOOST_AUTO_TEST_SUITE_END()
