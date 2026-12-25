/**********************************************************************************************************************
Title: Binary Tool Box
Author: Cavan Ray Theiss
Date: 10/14/2026
Description/Purpose:

Functions for getting the binary code and frequency maps of files to compress/decompress

**********************************************************************************************************************/

#include "cronchHeaders.h"

/***************************************************************************
*
*      Open file in binary mode
*      
***************************************************************************/

// input: file name
// output: Vector of bytes

std::vector<std::byte> fileReader(const std::string& fileToOpen){
    
    std::ifstream file(fileToOpen, std::ios::binary | std::ios::ate);
    if(!file) throw std::runtime_error("Cannot open file");

    auto size = file.tellg();
    if (size < 0) throw std::runtime_error("Cannot determine file size");
    file.seekg(0, std::ios::beg);

    std::vector<std::byte> fileInBytes(static_cast<size_t>(size));
    file.read(
                reinterpret_cast<char*>(fileInBytes.data()), 
                static_cast<std::streamsize>(size)
        );
    fileInBytes.resize(file.gcount()); // in case of short read
    
    return fileInBytes;
}

//**********************************************************************************************************************
// counts the number of times each byte appears throughout the whole file
//**********************************************************************************************************************

void byteFrequencyCounter(const std::vector<uint8_t>& data, uint32_t freq[256]){
    std::memset(freq, 0, sizeof(uint32_t) * 256);
    for (uint8_t byte : data){
        ++freq[byte];
    }
}

//**********************************************************************************************************************
