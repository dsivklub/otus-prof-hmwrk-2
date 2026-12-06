#include <gtest/gtest.h>
#include <string>
#include "../src/ip.h"
#include "../src/ip_type_trait.h"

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

    ip_pool.sort();
    IP_pool<4> ip_filter = ip_pool.filter(101);
    bool cond = (ip_filter.get_data().size() == 1) &&
         ip_filter.get_data()[0].get_data() == std::array<uint8_t, 4>{101, 123, 11, 10};
    EXPECT_TRUE(cond);
}

TEST(IP_TEST, TYPE_TRAIT) {
    // тестирование прототепирование типов (тип должен быть целочисленным)
    EXPECT_TRUE(is_valid_container_v<int16_t>);
    EXPECT_TRUE(is_valid_container_v<uint8_t>);
    EXPECT_TRUE(is_valid_container_v<uint32_t>);
    EXPECT_TRUE(is_valid_container_v<uint16_t>);
    EXPECT_FALSE(is_valid_container_v<float>);
    EXPECT_FALSE(is_valid_container_v<double>);

    EXPECT_TRUE(is_valid_container_v<std::vector<int>>);
    EXPECT_TRUE(is_valid_container_v<std::vector<uint8_t>>);
    EXPECT_FALSE(is_valid_container_v<std::vector<float>>);

    EXPECT_TRUE((is_valid_container_v<std::array<int, 4>>));
    EXPECT_TRUE((is_valid_container_v<std::array<uint16_t, 4>>));
    EXPECT_FALSE((is_valid_container_v<std::array<float, 4>>));

    EXPECT_TRUE(is_valid_container_v<std::list<int>>);
    EXPECT_TRUE(is_valid_container_v<std::list<uint8_t>>);
    EXPECT_FALSE(is_valid_container_v<std::list<float>>);

    EXPECT_TRUE((is_valid_container_v<std::tuple<int, int, int>>));
    EXPECT_FALSE((is_valid_container_v<std::tuple<int, float, int>>));
    EXPECT_FALSE((is_valid_container_v<std::tuple<int, int, double>>));

    EXPECT_TRUE(is_valid_container_v<std::string>);
}

// TEST(IP_TEST, HASH_TEST) {
//     std::string path = "./ip_filter.tsv";
//     IP_pool<4> ip_pool{};
//     std::ifstream file{path};
//     file >> ip_pool;

//     /* sort */
//     ip_pool.sort();

//     /* first filtration */
//     IP_pool<4> ip_pool_1 = ip_pool.filter(1);
//     IP_pool<4> ip_pool_2 = ip_pool.filter(46, 70);
//     IP_pool<4> ip_pool_3 = ip_pool.filter_any(46);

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
