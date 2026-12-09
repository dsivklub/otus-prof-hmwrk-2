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

#include "ip_type_trait.h"

// is_valid_container_v -> рассматривает, что контейнер поддерживается (один из валидных), а также
// добавляет проверку на то, что его тип целочисленный (кроме строчки)

namespace template_IP {

template<typename Container>
class IP {
public:
    IP() = default;
    IP(const Container& data) : m_data{data} {};
    IP(Container&& data) : m_data{std::move(data)} {};
    IP(const IP& ip) : m_data{ip.m_data} {};
    IP(IP&& ip) : m_data{std::move(m_data)} {};
    IP& operator=(const IP& ip) {
        return IP{ip};
    }
    IP& operator=(IP&& ip) {
        return IP{std::move(ip)};
    }
    const Container& get_data() const {
        return m_data;
    }

private:
    static_assert(is_valid_container_v<Container>,
            "Container type for IP class must be "
            "std::vector/std::list/std::array/std::tuple/std::string of "
            "integer type or basic integer type");
    Container m_data {};
};

// * Реализации с cppreference
// template<class T, class Allocator = std::allocator<T>> class vector;
// template<class T, class Allocator = std::allocator<T>> class list;
// template<class T, std::size_t N> struct array;
// template <class... Types> class tuple;
// template<class CharT, class Traits = std::char_traits<CharT>, class Allocator = std::allocator<CharT>> class basic_string;

// пытаемся подставить : шаблон Container<T, allocator> (валиден для std::vector/std::list)
template<
    template <typename, typename> typename Container,
    typename T, typename alloc = std::allocator<T>
>
void print_ip(const IP<Container<T, alloc>>& ip) {
    auto it = ip.get_data().cbegin();
    if (it != ip.get_data().cend()) {
        std::cout << *it;
        it++;
    } else {
        return;
    }
    while (it != ip.get_data().cend()) {
        std::cout << "." << *it;
        it++;
    }
    std::cout << std::endl;
}

// пытаемся подставить : шаблон Container<T, size_t> (валиден для std::array)
template<
    template<typename, size_t> typename Container,
    typename T, size_t N
>
void print_ip(const IP<Container<T, N>>& ip) {
    for (size_t i = 0; i < N - 1; i++) {
        std::cout << ip.get_data()[i] << ".";
    }
    std::cout << ip.get_data()[N-1] << std::endl;
}

// шаблон для целочисленного типа
template<typename T>
auto print_ip(const IP<T>& ip) -> std::enable_if_t<std::is_integral_v<T>> {
    auto data = static_cast<std::make_unsigned_t<T>>(ip.get_data());
    const auto p_data = &data;
    const std::size_t size = sizeof(data);
    const unsigned char* p_data_bit = reinterpret_cast<const unsigned char*>(p_data);

    const unsigned char* p_data_it = p_data_bit + size - 1;
    if (p_data_it >= p_data_bit) {
        std::cout << static_cast<int>(*p_data_it);
        if (p_data_it == p_data_bit) {std::cout << std::endl; return;}
        p_data_it--;
    } else {
        return;
    }
    while (p_data_it >= p_data_bit) {
        std::cout << "." << static_cast<int>(*p_data_it);
        p_data_it--;
    }
    std::cout << std::endl;
}

// рекурсивный вывод std::tuple
template<std::size_t I = 0, typename ...Args>
auto print(std::tuple<Args...> data) -> std::enable_if_t<I + 1 == sizeof...(Args)> {
    // последний элемент печатаем без точки
    std::cout << std::get<I>(data);
}

template<std::size_t I = 0, typename ...Args>
auto print(std::tuple<Args...> data) -> std::enable_if_t<I + 1 < sizeof...(Args)> {
    std::cout << std::get<I>(data) << ".";
    print<I + 1, Args...>(data);
}

// пытаемся подставить шаблон для std::tuple
template<
    template<typename ...> typename Container,
    typename ...Args
>
void print_ip(const IP<Container<Args...>>& ip) {
    print(ip.get_data());
    std::cout << std::endl;
}

// пытаемся подстваить шаблон для std::string
template<
    template<typename, typename, typename> typename Container,
    typename CharT, typename Traits = std::char_traits<CharT>,
    typename Allocator = std::allocator<CharT>
>
void print_ip(const IP<Container<CharT, Traits, Allocator>> ip) {
    std::cout << ip.get_data() << std::endl;
}

// обёртка над print, если сразу прокинут только валидный контейнер -> сначала надо создать
template<typename T, std::enable_if_t<is_valid_container_v<T>, int> = 0>
void print_ip(const T& value) {
    print_ip(IP<T>{value});
}

}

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
    // Container m_data {};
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
        auto it_first = m_data.begin(); auto it_second = m_data.end();
        int l = -1; int r = -1;
        uint8_t target = 0;

        for (size_t i = 0; i < list.size(); i++) {
            target = static_cast<uint8_t>(list[i]);

            // ищем в учаске, который нашли на предыдущем шаге
            // (сужаем поиск)
            it_first = std::lower_bound(it_first, it_second, target,
                [i](const IP<SIZE>& ip, int val) {
                    return ip.get_data()[i] > val;
            });
            it_second = std::upper_bound(it_first, it_second, target,
                [i](int val, const IP<SIZE>& ip) {
                    return val > ip.get_data()[i];
            });

            if (it_first == it_second) {
                return IP_pool<SIZE>{};
            }
        }
        std::copy(it_first, it_second, std::back_inserter(data_filter));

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
