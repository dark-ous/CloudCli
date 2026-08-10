#include <iostream>
#include "utils/utils.hpp"

// add flags reader

std::string Util::urlEncoder(const std::string &url)
{

    std::string result = "";

    std::string hex_lut = "0123456789ABCDEF";

    for (const char &c : url)
    {
        if (std::isalnum(c))
        {
            result += c;
        }
        else
        {

            int value = static_cast<int>(c);

            result += "%";

            /* important */
            result += hex_lut[value >> 4];
            result += hex_lut[value & 0x0F];
        }
    };
    return result;
}