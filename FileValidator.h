#pragma once
#include <string>
#include <istream>
#include <cstdint>

class FileValidator {
public:
    static constexpr const char* EXPECTED_SIGNATURE = "GAME_SAVE_V1";
    static constexpr int EXPECTED_VERSION = 1;

    static uint32_t calculateCRC32(const std::string& data);
    static bool validateSignature(std::istream& stream);
    static bool validateVersion(std::istream& stream, int& outVersion);
    static bool validateChecksum(std::istream& stream, uint32_t& outChecksum, std::string& outPayload);
    static bool validate(const std::string& filename);
};
