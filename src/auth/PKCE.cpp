#include "auth/PKCE.hpp"


std::string PKCE::base64UrlEncode(const unsigned char* data,size_t length)
{
    // 3byte = 4 char in base64 char 32bytes give 44char
    int encodedLength = 4 * ((static_cast<int>(length) + 2) / 3);

    //adds extra memory for null termination
    std::vector<unsigned char> encoded(encodedLength + 1);

    //actual encorder  takes data gives encoded
    EVP_EncodeBlock(encoded.data(),data,static_cast<int>(length));

    //changes to string
    std::string result(reinterpret_cast<char*>(encoded.data()),encodedLength);


    //makes it compatible for url 
    for (char& c : result)
    {
        if (c == '+')
            c = '-';
        else if (c == '/')
            c = '_';
    }

    //makes sure  the encoded string does not have any = at the end
    while (!result.empty() && result.back() == '=')
    {
        result.pop_back();
    }

    return result;
}


std::string PKCE::generateVerifier()
{
    std::array<unsigned char, 32> bytes;
    
    if (RAND_bytes(bytes.data(),static_cast<int>(bytes.size())) != 1)
    /* we have to use static cast cuz rand_bytes expect 32-bit signed int as the 2nd parameter
    but bytes.data() return type is std::size_t which depnds on the os 
    linux (unsignged long) windows (unsigned long long) both 8 bytes i.e 64 bit unsigned int
    So, static_cast  convert a value from one data type to another compatible data type
    */
    {
        throw std::runtime_error(
            "Failed to generate verifier"
        );
    }

    return base64UrlEncode(
        bytes.data(),     //bytes.data() gives adderess of the first element (start from here )
        bytes.size()  //till this many values are not randomized 
    );
}


std::string PKCE::generateChallenge(const std::string& verifier){

    unsigned char hash[SHA256_DIGEST_LENGTH]; //32
    
    SHA256(reinterpret_cast<const unsigned char*>(verifier.data()),
            verifier.size(),
            hash);
    return base64UrlEncode(hash,SHA256_DIGEST_LENGTH);

}
