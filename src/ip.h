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
    IP_pool<SIZE> filter(std::vector<int> list) const {
        std::vector<IP<SIZE>> data_filter{};
        int idx_first = 0; int idx_second = m_data.size();
        int l = -1; int r = -1;
        uint8_t target = 0;

        for (size_t i = 0; i < list.size(); i++) {
            target = static_cast<uint8_t>(list[i]);
            // ищем в учаске, который нашли на предыдущем шаге
            // (сужаем поиск)
            l = idx_first; r = idx_second;

            /* find first index */
            while (l < r) {
                int m = l + (r - l) / 2;
                if (m_data[m].get_data()[i] > target) {
                    l = m + 1;
                } else {
                    r = m;
                }
            }
            idx_first = l;

            /* find last index */
            l = idx_first; r = idx_second;
            while (l < r) {
                int m = l + (r - l) / 2;

                if (m_data[m].get_data()[i] < target) {
                    r = m;
                } else {
                    l = m + 1;
                }
            }
            idx_second = l;

            if (idx_first == idx_second) {
                return IP_pool<SIZE>{};
            }
        }
        std::copy(m_data.begin() + idx_first, m_data.begin() + idx_second,
            std::back_inserter(data_filter));

        return IP_pool<SIZE>{std::move(data_filter)};
    }

    template<typename... Args>
    IP_pool<SIZE> filter(int first, Args... args) const {
        return filter(std::initializer_list<int>{first, args...});
    }

    IP_pool<SIZE> filter_any(int value) {
        std::vector<IP<SIZE>> data_filter{};
        for (size_t i = 0; i < m_data.size(); i++) {
            const auto ip_data = m_data[i].get_data();
            if (std::find(ip_data.begin(), ip_data.end(), value) != ip_data.end()) {
                data_filter.push_back(IP<SIZE>{std::move(ip_data)});
            }
        }
        return IP_pool<SIZE>{std::move(data_filter)};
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
