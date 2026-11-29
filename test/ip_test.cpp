#include <gtest/gtest.h>
#include <string>
#include "../src/ip.h"

TEST(IP_TEST, CONSTRUCT_IP_TEST) {
    std::string test_ip = "101.123.11.10";
    std::array<uint8_t, 4> expect_data {101, 123, 11, 10};
    IP<4> ip{test_ip};

    for (size_t i = 0; i < 4; i++) {
        EXPECT_EQ(ip.get_data()[i], expect_data[i]);
    }
}

TEST(IP_TEST, NON_VALID_DATA_TEST) {
    std::string test_ip = "101.123.0";
    EXPECT_THROW(IP<4>{test_ip}, std::invalid_argument);
}

TEST(IP_TEST, NON_VALID_DATA_TES_BIG_NUMBER) {
    std::string test_ip = "365.123.123.111";
    EXPECT_THROW(IP<4>{test_ip}, std::invalid_argument);
}

TEST(IP_TEST, FILTER) {
    IP_pool<4> ip_pool {
        {
            IP<4> {std::array<uint8_t, 4>{101, 123, 11, 10}},
            IP<4> {std::array<uint8_t, 4>{121, 253, 10, 10}},
            IP<4> {std::array<uint8_t, 4>{132, 153, 15, 20}}
        }
    };

    IP_pool<4> ip_filter = ip_pool.filter([](const IP<4>& ip) { return ip.get_data()[0] == 101; });
    bool cond = (ip_filter.get_data().size() == 1) &&
         ip_filter.get_data()[0].get_data() == ip_pool.get_data()[0].get_data();
    EXPECT_TRUE(cond);
}

// TEST(IP_TEST, HASH_TEST) {
//     std::string path = "./ip_filter.tsv";
//     IP_pool<4> ip_pool{};
//     std::ifstream file{path};
//     file >> ip_pool;

//     /* sort */
//     ip_pool.sort();

//     /* first filtration */
//     IP_pool<4> ip_pool_1 = ip_pool.filter([](const IP<4>& ip) { return ip.get_data()[0] == 1; });
//     IP_pool<4> ip_pool_2 = ip_pool.filter([](const IP<4>& ip) { return (ip.get_data()[0] == 46 &&
//                                                                         ip.get_data()[1] == 70); });
//     IP_pool<4> ip_pool_3 = ip_pool.filter([](const IP<4>& ip) { return (ip.get_data()[0] == 46 ||
//                                                                         ip.get_data()[1] == 46 ||
//                                                                         ip.get_data()[2] == 46 ||
//                                                                         ip.get_data()[3] == 46); });

//     std::ostringstream oss;
//     oss << ip_pool << ip_pool_1 << ip_pool_2 << ip_pool_3;

//     std::ofstream out{"out.tmp"};
//     out << ip_pool << ip_pool_1 << ip_pool_2 << ip_pool_3;
//     out.close();

//     std::system("md5sum out.tmp > hash.tmp");

//     std::string hash;
//     std::ifstream{"hash.tmp"} >> hash;
//     EXPECT_EQ(hash, "24e7a7b2270daee89c64d3ca5fb3da1a");
// }
