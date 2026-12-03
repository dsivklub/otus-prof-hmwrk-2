#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include "src/ip.h"

int main(int argc, char const *argv[]) {

    try {

        /* create container for ip */
        IP_pool<4> ip_pool{};
        std::cin >> ip_pool;

        /* sort */
        ip_pool.sort();

        IP_pool<4> ip_pool_1 = ip_pool.filter(1);
        IP_pool<4> ip_pool_2 = ip_pool.filter(46, 70);
        IP_pool<4> ip_pool_3 = ip_pool.filter_any(46);

        /* print data in CLI */
        std::cout << ip_pool << ip_pool_1 << ip_pool_2 << ip_pool_3;
    } catch(const std::exception &e) {
        std::cout << e.what() << std::endl;
    }
}
