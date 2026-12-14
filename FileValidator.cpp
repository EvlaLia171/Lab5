#include "FileValidator.h"
#include <fstream>
#include <sstream>

uint32_t FileValidator::calculateCRC32(const std::string& data) {
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char byte : data) {
        crc ^= static_cast<uint32_t>(byte);
        for (int bit = 0; bit < 8; ++bit) {
            if (crc & 1u) {
                crc = (crc >> 1) ^ 0xEDB88320u;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

bool FileValidator::validateSignature(std::istream& stream) {
    std::string line;
    if (!std::getline(stream, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line == EXPECTED_SIGNATURE;
}

bool FileValidator::validateVersion(std::istream& stream, int& outVersion) {
    std::string line;
    if (!std::getline(stream, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    try {
        size_t pos = 0;
        int ver = std::stoi(line, &pos);
        if (pos != line.size() || ver != EXPECTED_VERSION) return false;
        outVersion = ver;
        return true;
    } catch (...) {
        return false;
    }
}

bool FileValidator::validateChecksum(std::istream& stream, uint32_t& outChecksum, std::string& outPayload) {
    std::string line;
    if (!std::getline(stream, line)) return false;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) return false;

    uint32_t expectedCrc = 0;
    try {
        size_t pos = 0;
        unsigned long val = std::stoul(line, &pos, 16);
        if (pos != line.size()) return false;
        expectedCrc = static_cast<uint32_t>(val);
    } catch (...) {
        return false;
    }

    std::ostringstream payloadStream;
    payloadStream << stream.rdbuf();
    std::string payload = payloadStream.str();
    if (payload.empty()) return false;

    uint32_t actualCrc = calculateCRC32(payload);
    if (actualCrc != expectedCrc) return false;

    outChecksum = expectedCrc;
    outPayload = std::move(payload);
    return true;
}

bool FileValidator::validate(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) return false;

    if (!validateSignature(file)) return false;

    int version = 0;
    if (!validateVersion(file, version)) return false;

    uint32_t checksum = 0;
    std::string payload;
    if (!validateChecksum(file, checksum, payload)) return false;

    return true;
}
