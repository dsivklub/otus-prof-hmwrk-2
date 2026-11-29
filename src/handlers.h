#include <vector>
#include <string>
#include <cstdint>
#include <stdexcept>

std::vector<std::string> split(const std::string &str, char d)
{
    std::vector<std::string> r;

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

uint8_t cast_str_to_uint8_t(std::string str) {
    unsigned long val = std::stoul(str);
    if (val > UINT8_MAX) {
        throw std::out_of_range("Value exceeds uint8_t maximum (255)");
    }

    return static_cast<uint8_t>(val);
}
