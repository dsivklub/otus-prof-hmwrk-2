#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using Ip_container = std::vector<std::string>;
using Ip_pool = std::vector<Ip_container>;

// ("",  '.') -> [""]
// ("11", '.') -> ["11"]
// ("..", '.') -> ["", "", ""]
// ("11.", '.') -> ["11", ""]
// (".11", '.') -> ["", "11"]
// ("11.22", '.') -> ["11", "22"]
Ip_container split(const std::string &str, char d)
{
    Ip_container r;

    // ? std::string::size_type ?= std::size_t (можно ли заменить)
    std::string::size_type start = 0;
    std::string::size_type stop = str.find_first_of(d);
    while(stop != std::string::npos)
    {
        r.push_back(str.substr(start, stop - start));

        start = stop + 1;
        stop = str.find_first_of(d, start);
    }

    r.push_back(str.substr(start));

    return r;
}

void print_ip(const Ip_container ip) {
    for (size_t i = 0; i < ip.size() - 1; i++) {
        std::cout << ip[i] << ".";
    }
    std::cout << ip[ip.size() - 1] << std::endl;
}

void print_ip_pool(const Ip_pool& ip_pool) {
    std::for_each(ip_pool.cbegin(), ip_pool.cend(), print_ip);
}

void print_ip_pool(Ip_pool& ip_pool,
     std::function<bool(const Ip_container&, const Ip_container&)> compare_func) {
        std::sort(ip_pool.begin(), ip_pool.end(), compare_func);
        print_ip_pool(ip_pool);
}

void print_ip_pool_filter(const Ip_pool& ip_pool, std::function<void(const Ip_container&)> print_filter) {
    std::for_each(ip_pool.cbegin(), ip_pool.cend(), print_filter);
}

int main(int argc, char const *argv[])
{
    try
    {
        Ip_pool ip_pool;

        for(std::string line; std::getline(std::cin, line);)
        {
            Ip_container v = split(line, '\t');
            ip_pool.push_back(split(v.at(0), '.'));
        }

        print_ip_pool(ip_pool,
                [](const Ip_container &lhs, const Ip_container &rhs)
                  {
                    //* реализация сравнения двух векторов строк - ip
                      for(std::size_t i = 0; i < lhs.size() && i < rhs.size(); ++i)
                      {
                          const int left = std::stoi(lhs[i]);
                          const int right = std::stoi(rhs[i]);
                          if(left != right)
                          {
                              return left > right;
                          }
                      }
                      return lhs.size() > rhs.size();
                  });

        // 222.173.235.246
        // 222.130.177.64
        // 222.82.198.61
        // ...
        // 1.70.44.170
        // 1.29.168.152
        // 1.1.234.8
        print_ip_pool_filter(ip_pool,
            [](const Ip_container& ip) {
                if (std::stoi(ip[0]) == 1) {
                        for (size_t i = 0; i < ip.size() - 1; i++) {
                            std::cout << ip[i] << ".";
                        }
                        std::cout << ip[ip.size() - 1] << std::endl;
                }
        });

        // 1.231.69.33
        // 1.87.203.225
        // 1.70.44.170
        // 1.29.168.152
        // 1.1.234.8

        print_ip_pool_filter(ip_pool,
            [](const Ip_container& ip) {
                if (std::stoi(ip[0]) == 46 && std::stoi(ip[1]) == 70) {
                        for (size_t i = 0; i < ip.size() - 1; i++) {
                            std::cout << ip[i] << ".";
                        }
                        std::cout << ip[ip.size() - 1] << std::endl;
                }
        });

        // 46.70.225.39
        // 46.70.147.26
        // 46.70.113.73
        // 46.70.29.76

       print_ip_pool_filter(ip_pool,
            [](const Ip_container& ip) {
                bool is_print = false;
                for (const auto& str : ip) {
                    if (str == "46") {
                        is_print = true;
                    }
                }

                if (is_print) {
                        for (size_t i = 0; i < ip.size() - 1; i++) {
                            std::cout << ip[i] << ".";
                        }
                        std::cout << ip[ip.size() - 1] << std::endl;
                }
        });

        // 186.204.34.46
        // 186.46.222.194
        // 185.46.87.231
        // 185.46.86.132
        // 185.46.86.131
        // 185.46.86.131
        // 185.46.86.22
        // 185.46.85.204
        // 185.46.85.78
        // 68.46.218.208
        // 46.251.197.23
        // 46.223.254.56
        // 46.223.254.56
        // 46.182.19.219
        // 46.161.63.66
        // 46.161.61.51
        // 46.161.60.92
        // 46.161.60.35
        // 46.161.58.202
        // 46.161.56.241
        // 46.161.56.203
        // 46.161.56.174
        // 46.161.56.106
        // 46.161.56.106
        // 46.101.163.119
        // 46.101.127.145
        // 46.70.225.39
        // 46.70.147.26
        // 46.70.113.73
        // 46.70.29.76
        // 46.55.46.98
        // 46.49.43.85
        // 39.46.86.85
        // 5.189.203.46
    }
    catch(const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
