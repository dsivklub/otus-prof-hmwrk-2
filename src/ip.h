#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>
#include <array>
#include <limits>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdint>
#include <stdexcept>
#include "handlers.h"

using IP_container = std::array<std::string, 4>;

template<size_t SIZE>
class IP {
public:
    IP() = default;
    explicit IP(std::string str)
    {
        //* split logic
        std::stringstream ss{str};
        for (size_t i = 0; i < SIZE; i++) {
            unsigned int part = 0;
            if (!(ss >> part) || part > 255) {
                throw std::invalid_argument("IP adress part more than 255: " + std::to_string(part));
            }
            m_data[i] = static_cast<uint8_t>(part);

            // check dot (on last position don't have dot)
            if (i < SIZE - 1) {
                char dot = 0;
                if (!(ss >> dot) || dot != '.') {
                    throw std::invalid_argument("IP adress not in valid form");
                }
            }
        }
    }
    explicit IP(const std::array<uint8_t, SIZE>& data): m_data{data} {};

    IP(const IP& ip) {
        for (size_t i = 0; i < ip.m_data.size(); i++) {
            m_data[i] = ip.m_data[i];
        }
    }
    IP(IP&& ip) {
        m_data = std::move(ip.m_data);
        for (size_t i = 0; i < SIZE; i++) ip.m_data[i] = 0;
    }

    IP& operator=(const IP& ip) {
        for (size_t i = 0; i < SIZE; i++) m_data[i] = ip.m_data[i];
        return *this;
    }

    IP& operator=(IP&& ip) {
        m_data = std::move(ip.m_data);
        ip.m_data = std::array<uint8_t, SIZE>{};
        return *this;
    }

    const std::array<uint8_t, SIZE> get_data() const {
        return m_data;
    }

    friend std::ostream& operator<<(std::ostream& os, IP<SIZE>& ip)
    {
        for (size_t i = 0; i < SIZE - 1; i++) {
            os << std::to_string(ip.m_data[i]) << ".";
        }
        os << std::to_string(ip.m_data[SIZE - 1]) << std::endl;
        return os;
    }

    friend std::istream& operator>>(std::istream& is, IP<SIZE>& ip) {
        for (size_t i = 0; i < SIZE; i++) {
            unsigned int part = 0;

            if (!(is >> part)) {
                if (i == 0) return is; // штатный конец файла
                throw std::invalid_argument("Unexpected end of input inside IP");
            }

            if (part > 255) {
                throw std::invalid_argument("IP address part more than 255: " +
                std::to_string(part));
            }
            ip.m_data[i] = static_cast<uint8_t>(part);

            // check dot (on last position don't have dot)
            if (i < SIZE - 1) {
                char dot = 0;
                if (!(is >> dot) || dot != '.') {
                    throw std::invalid_argument("IP adress not in valid form");
                }
            }
        }
        return is;
    }

private:
    // RAII
    std::array<uint8_t, SIZE> m_data {}; // container for data
};

template <size_t SIZE>
class IP_pool {
public:
    IP_pool() = default;
    IP_pool(const std::vector<IP<SIZE>>& data): m_data{data}
        {}

    std::vector<IP<SIZE>> get_data() const {
        return m_data;
    }

    struct DEFAULT_COMPARE_IP {
        bool operator()(const IP<SIZE>& ip1, const IP<SIZE>& ip2) const {
            return ip1.get_data() > ip2.get_data();
        }
    };

    /* sort all data in IP pool */
    template<typename Predicate = DEFAULT_COMPARE_IP>
    void sort(Predicate pred = {}) {
        std::sort(m_data.begin(), m_data.end(), pred);
    }

    /* filter all values of ip  */
    template<typename Predicate>
    IP_pool<SIZE> filter(Predicate pred) const {
        std::vector<IP<SIZE>> data_filter{};
        std::copy_if(m_data.begin(), m_data.end(), std::back_inserter(data_filter), pred);
        return IP_pool<SIZE>{std::move(data_filter)}; /* create new pool under new filtration data */
    }

    friend std::istream& operator>>(std::istream& is, IP_pool& ip_pool) {
        IP<SIZE> ip_tmp;
        while (is >> ip_tmp) {
            ip_pool.m_data.push_back(ip_tmp);
            is.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // пропуск символов до '/n'
        }
        return is;
    }
    friend std::ostream& operator<<(std::ostream& os, IP_pool& ip_pool) {
        for (size_t i = 0; i < ip_pool.m_data.size(); i++) {
            os << ip_pool.m_data[i];
        }
        return os;
    }

private:
    std::vector<IP<SIZE>> m_data;
};
