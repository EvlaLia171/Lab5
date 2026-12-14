#include "GameMemento.h"
#include <sstream>
#include <stdexcept>
#include <cctype>

namespace {

std::string escapeJsonStr(const std::string& s) {
    std::ostringstream oss;
    for (char c : s) {
        if (c == '"') oss << "\\\"";
        else if (c == '\\') oss << "\\\\";
        else if (c == '\n') oss << "\\n";
        else if (c == '\r') oss << "\\r";
        else if (c == '\t') oss << "\\t";
        else oss << c;
    }
    return oss.str();
}

// Простой рекурсивный парсер JSON для строгой проверки структуры и типов
class SimpleJsonParser {
private:
    const std::string& src_;
    size_t pos_ = 0;

    void skipWs() {
        while (pos_ < src_.size() && std::isspace(static_cast<unsigned char>(src_[pos_]))) {
            ++pos_;
        }
    }

    void expectChar(char expected) {
        skipWs();
        if (pos_ >= src_.size() || src_[pos_] != expected) {
            throw std::runtime_error(std::string("Ошибка формата JSON: ожидался символ '") + expected + "'");
        }
        ++pos_;
    }

    std::string parseString() {
        skipWs();
        expectChar('"');
        std::string result;
        while (pos_ < src_.size()) {
            char c = src_[pos_++];
            if (c == '"') return result;
            if (c == '\\') {
                if (pos_ >= src_.size()) throw std::runtime_error("Незавершённая escape-последовательность в JSON");
                char esc = src_[pos_++];
                if (esc == '"') result += '"';
                else if (esc == '\\') result += '\\';
                else if (esc == 'n') result += '\n';
                else if (esc == 'r') result += '\r';
                else if (esc == 't') result += '\t';
                else result += esc;
            } else {
                result += c;
            }
        }
        throw std::runtime_error("Незакрытая строка в JSON");
    }

    int parseInt() {
        skipWs();
        size_t start = pos_;
        if (pos_ < src_.size() && src_[pos_] == '-') ++pos_;
        if (pos_ >= src_.size() || !std::isdigit(static_cast<unsigned char>(src_[pos_]))) {
            throw std::runtime_error("Ошибка формата JSON: ожидалось целое число");
        }
        while (pos_ < src_.size() && std::isdigit(static_cast<unsigned char>(src_[pos_]))) {
            ++pos_;
        }
        try {
            return std::stoi(src_.substr(start, pos_ - start));
        } catch (...) {
            throw std::runtime_error("Переполнение целого числа при чтении JSON");
        }
    }

    bool parseBool() {
        skipWs();
        if (src_.compare(pos_, 4, "true") == 0) {
            pos_ += 4;
            return true;
        }
        if (src_.compare(pos_, 5, "false") == 0) {
            pos_ += 5;
            return false;
        }
        throw std::runtime_error("Ошибка формата JSON: ожидалось булево значение (true/false)");
    }

    void expectKey(const std::string& expectedKey) {
        std::string key = parseString();
        if (key != expectedKey) {
            throw std::runtime_error("Ошибка структуры JSON: ожидался ключ '" + expectedKey + "', получен '" + key + "'");
        }
        expectChar(':');
    }

    UnitData parseUnit() {
        UnitData u;
        expectChar('{');
        expectKey("id"); u.id = parseInt(); expectChar(',');
        expectKey("type"); u.type = parseString(); expectChar(',');
        expectKey("health"); u.health = parseInt(); expectChar(',');
        expectKey("attack"); u.attack = parseInt(); expectChar(',');
        expectKey("armor"); u.armor = parseInt(); expectChar(',');
        expectKey("x"); u.x = parseInt(); expectChar(',');
        expectKey("y"); u.y = parseInt(); expectChar(',');
        expectKey("currentOrder"); u.currentOrder = parseString(); expectChar(',');
        expectKey("actionPoints"); u.actionPoints = parseInt(); expectChar(',');
        expectKey("state"); u.state = parseString();
        expectChar('}');
        return u;
    }

    BuildingData parseBuilding() {
        BuildingData b;
        expectChar('{');
        expectKey("id"); b.id = parseInt(); expectChar(',');
        expectKey("type"); b.type = parseString(); expectChar(',');
        expectKey("health"); b.health = parseInt(); expectChar(',');
        expectKey("x"); b.x = parseInt(); expectChar(',');
        expectKey("y"); b.y = parseInt(); expectChar(',');
        expectKey("level"); b.level = parseInt(); expectChar(',');
        expectKey("buildProgress"); b.buildProgress = parseInt(); expectChar(',');
        expectKey("storedResources"); b.storedResources = parseInt();
        expectChar('}');
        return b;
    }

    BaseData parseBase() {
        BaseData base;
        expectChar('{');
        expectKey("health"); base.health = parseInt(); expectChar(',');
        expectKey("defenseLevel"); base.defenseLevel = parseInt(); expectChar(',');
        expectKey("maxUnits"); base.maxUnits = parseInt(); expectChar(',');
        expectKey("currentUnits"); base.currentUnits = parseInt(); expectChar(',');
        expectKey("resources"); base.resources = parseInt(); expectChar(',');
        expectKey("wood"); base.wood = parseInt(); expectChar(',');
        expectKey("metal"); base.metal = parseInt(); expectChar(',');
        expectKey("gold"); base.gold = parseInt(); expectChar(',');
        expectKey("energy"); base.energy = parseInt(); expectChar(',');
        expectKey("x"); base.x = parseInt(); expectChar(',');
        expectKey("y"); base.y = parseInt(); expectChar(',');
        expectKey("destroyedUnitsCount"); base.destroyedUnitsCount = parseInt(); expectChar(',');
        expectKey("nextUnitId"); base.nextUnitId = parseInt(); expectChar(',');
        expectKey("nextBuildingId"); base.nextBuildingId = parseInt(); expectChar(',');
        expectKey("buildings");
        expectChar('[');
        skipWs();
        if (pos_ < src_.size() && src_[pos_] != ']') {
            while (true) {
                base.buildings.push_back(parseBuilding());
                skipWs();
                if (pos_ < src_.size() && src_[pos_] == ',') {
                    ++pos_;
                } else {
                    break;
                }
            }
        }
        expectChar(']');
        expectChar('}');
        return base;
    }

    MapData parseMap() {
        MapData map;
        expectChar('{');
        expectKey("width"); map.width = parseInt(); expectChar(',');
        expectKey("height"); map.height = parseInt(); expectChar(',');
        expectKey("terrainTypes");
        expectChar('[');
        skipWs();
        if (pos_ < src_.size() && src_[pos_] != ']') {
            while (true) {
                std::vector<int> row;
                expectChar('[');
                skipWs();
                if (pos_ < src_.size() && src_[pos_] != ']') {
                    while (true) {
                        row.push_back(parseInt());
                        skipWs();
                        if (pos_ < src_.size() && src_[pos_] == ',') {
                            ++pos_;
                        } else {
                            break;
                        }
                    }
                }
                expectChar(']');
                map.terrainTypes.push_back(std::move(row));
                skipWs();
                if (pos_ < src_.size() && src_[pos_] == ',') {
                    ++pos_;
                } else {
                    break;
                }
            }
        }
        expectChar(']');
        expectChar('}');
        return map;
    }

    NeutralObjectData parseNeutralObject() {
        NeutralObjectData obj;
        expectChar('{');
        expectKey("type"); obj.type = parseString(); expectChar(',');
        expectKey("x"); obj.x = parseInt(); expectChar(',');
        expectKey("y"); obj.y = parseInt(); expectChar(',');
        expectKey("isUsed"); obj.isUsed = parseBool(); expectChar(',');
        expectKey("charges"); obj.charges = parseInt();
        expectChar('}');
        return obj;
    }

    std::vector<std::string> parseStringArray() {
        std::vector<std::string> arr;
        expectChar('[');
        skipWs();
        if (pos_ < src_.size() && src_[pos_] != ']') {
            while (true) {
                arr.push_back(parseString());
                skipWs();
                if (pos_ < src_.size() && src_[pos_] == ',') {
                    ++pos_;
                } else {
                    break;
                }
            }
        }
        expectChar(']');
        return arr;
    }

    GameProgressData parseProgress() {
        GameProgressData prog;
        expectChar('{');
        expectKey("currentResearch"); prog.currentResearch = parseString(); expectChar(',');
        expectKey("researchProgress"); prog.researchProgress = parseInt(); expectChar(',');
        expectKey("completedResearches"); prog.completedResearches = parseStringArray(); expectChar(',');
        expectKey("productionQueue"); prog.productionQueue = parseStringArray(); expectChar(',');
        expectKey("turnNumber"); prog.turnNumber = parseInt(); expectChar(',');
        expectKey("activeMissions"); prog.activeMissions = parseStringArray();
        expectChar('}');
        return prog;
    }

public:
    explicit SimpleJsonParser(const std::string& src) : src_(src) {}

    GameMemento parseRoot(int version, uint32_t checksum) {
        std::vector<UnitData> units;
        BaseData base;
        MapData map;
        std::vector<NeutralObjectData> neutrals;
        GameProgressData progress;

        expectChar('{');
        expectKey("unitsData");
        expectChar('[');
        skipWs();
        if (pos_ < src_.size() && src_[pos_] != ']') {
            while (true) {
                units.push_back(parseUnit());
                skipWs();
                if (pos_ < src_.size() && src_[pos_] == ',') {
                    ++pos_;
                } else {
                    break;
                }
            }
        }
        expectChar(']');
        expectChar(',');

        expectKey("baseData");
        base = parseBase();
        expectChar(',');

        expectKey("mapData");
        map = parseMap();
        expectChar(',');

        expectKey("neutralObjectsData");
        expectChar('[');
        skipWs();
        if (pos_ < src_.size() && src_[pos_] != ']') {
            while (true) {
                neutrals.push_back(parseNeutralObject());
                skipWs();
                if (pos_ < src_.size() && src_[pos_] == ',') {
                    ++pos_;
                } else {
                    break;
                }
            }
        }
        expectChar(']');
        expectChar(',');

        expectKey("gameProgressData");
        progress = parseProgress();
        expectChar('}');

        skipWs();
        if (pos_ != src_.size()) {
            throw std::runtime_error("Лишние данные в конце JSON-файла");
        }

        if (map.width <= 0 || map.height <= 0 || static_cast<int>(map.terrainTypes.size()) != map.height) {
            throw std::runtime_error("Некорректные размеры карты в файле сохранения");
        }
        for (const auto& row : map.terrainTypes) {
            if (static_cast<int>(row.size()) != map.width) {
                throw std::runtime_error("Несовпадение ширины строки ландшафта в файле сохранения");
            }
        }

        return GameMemento(std::move(units), std::move(base), std::move(map),
                           std::move(neutrals), std::move(progress), version, checksum);
    }
};

} // namespace

GameMemento::GameMemento(std::vector<UnitData> units,
                         BaseData base,
                         MapData map,
                         std::vector<NeutralObjectData> neutralObjects,
                         GameProgressData progress,
                         int version,
                         uint32_t checksum)
    : unitsData_(std::move(units)),
      baseData_(std::move(base)),
      mapData_(std::move(map)),
      neutralObjectsData_(std::move(neutralObjects)),
      gameProgressData_(std::move(progress)),
      version_(version),
      checksum_(checksum) {}

const std::vector<UnitData>& GameMemento::getUnitsData() const { return unitsData_; }
const BaseData& GameMemento::getBaseData() const { return baseData_; }
const MapData& GameMemento::getMapData() const { return mapData_; }
const std::vector<NeutralObjectData>& GameMemento::getNeutralObjectsData() const { return neutralObjectsData_; }
const GameProgressData& GameMemento::getGameProgressData() const { return gameProgressData_; }
int GameMemento::getVersion() const { return version_; }
uint32_t GameMemento::getChecksum() const { return checksum_; }

void GameMemento::setChecksum(uint32_t checksum) { checksum_ = checksum; }

std::string GameMemento::toJson() const {
    std::ostringstream oss;
    oss << "{\n";

    // 1. Юниты
    oss << "  \"unitsData\": [\n";
    for (size_t i = 0; i < unitsData_.size(); ++i) {
        const auto& u = unitsData_[i];
        oss << "    {"
            << "\"id\":" << u.id << ","
            << "\"type\":\"" << escapeJsonStr(u.type) << "\","
            << "\"health\":" << u.health << ","
            << "\"attack\":" << u.attack << ","
            << "\"armor\":" << u.armor << ","
            << "\"x\":" << u.x << ","
            << "\"y\":" << u.y << ","
            << "\"currentOrder\":\"" << escapeJsonStr(u.currentOrder) << "\","
            << "\"actionPoints\":" << u.actionPoints << ","
            << "\"state\":\"" << escapeJsonStr(u.state) << "\""
            << "}";
        if (i + 1 < unitsData_.size()) oss << ",";
        oss << "\n";
    }
    oss << "  ],\n";

    // 2. База и здания
    oss << "  \"baseData\": {\n"
        << "    \"health\":" << baseData_.health << ",\n"
        << "    \"defenseLevel\":" << baseData_.defenseLevel << ",\n"
        << "    \"maxUnits\":" << baseData_.maxUnits << ",\n"
        << "    \"currentUnits\":" << baseData_.currentUnits << ",\n"
        << "    \"resources\":" << baseData_.resources << ",\n"
        << "    \"wood\":" << baseData_.wood << ",\n"
        << "    \"metal\":" << baseData_.metal << ",\n"
        << "    \"gold\":" << baseData_.gold << ",\n"
        << "    \"energy\":" << baseData_.energy << ",\n"
        << "    \"x\":" << baseData_.x << ",\n"
        << "    \"y\":" << baseData_.y << ",\n"
        << "    \"destroyedUnitsCount\":" << baseData_.destroyedUnitsCount << ",\n"
        << "    \"nextUnitId\":" << baseData_.nextUnitId << ",\n"
        << "    \"nextBuildingId\":" << baseData_.nextBuildingId << ",\n"
        << "    \"buildings\": [\n";
    for (size_t i = 0; i < baseData_.buildings.size(); ++i) {
        const auto& b = baseData_.buildings[i];
        oss << "      {"
            << "\"id\":" << b.id << ","
            << "\"type\":\"" << escapeJsonStr(b.type) << "\","
            << "\"health\":" << b.health << ","
            << "\"x\":" << b.x << ","
            << "\"y\":" << b.y << ","
            << "\"level\":" << b.level << ","
            << "\"buildProgress\":" << b.buildProgress << ","
            << "\"storedResources\":" << b.storedResources
            << "}";
        if (i + 1 < baseData_.buildings.size()) oss << ",";
        oss << "\n";
    }
    oss << "    ]\n"
        << "  },\n";

    // 3. Карта (ландшафт)
    oss << "  \"mapData\": {\n"
        << "    \"width\":" << mapData_.width << ",\n"
        << "    \"height\":" << mapData_.height << ",\n"
        << "    \"terrainTypes\": [\n";
    for (size_t r = 0; r < mapData_.terrainTypes.size(); ++r) {
        oss << "      [";
        for (size_t c = 0; c < mapData_.terrainTypes[r].size(); ++c) {
            oss << mapData_.terrainTypes[r][c];
            if (c + 1 < mapData_.terrainTypes[r].size()) oss << ",";
        }
        oss << "]";
        if (r + 1 < mapData_.terrainTypes.size()) oss << ",";
        oss << "\n";
    }
    oss << "    ]\n"
        << "  },\n";

    // 4. Нейтральные объекты
    oss << "  \"neutralObjectsData\": [\n";
    for (size_t i = 0; i < neutralObjectsData_.size(); ++i) {
        const auto& obj = neutralObjectsData_[i];
        oss << "    {"
            << "\"type\":\"" << escapeJsonStr(obj.type) << "\","
            << "\"x\":" << obj.x << ","
            << "\"y\":" << obj.y << ","
            << "\"isUsed\":" << (obj.isUsed ? "true" : "false") << ","
            << "\"charges\":" << obj.charges
            << "}";
        if (i + 1 < neutralObjectsData_.size()) oss << ",";
        oss << "\n";
    }
    oss << "  ],\n";

    // 5. Игровой прогресс
    oss << "  \"gameProgressData\": {\n"
        << "    \"currentResearch\":\"" << escapeJsonStr(gameProgressData_.currentResearch) << "\",\n"
        << "    \"researchProgress\":" << gameProgressData_.researchProgress << ",\n"
        << "    \"completedResearches\": [";
    for (size_t i = 0; i < gameProgressData_.completedResearches.size(); ++i) {
        oss << "\"" << escapeJsonStr(gameProgressData_.completedResearches[i]) << "\"";
        if (i + 1 < gameProgressData_.completedResearches.size()) oss << ",";
    }
    oss << "],\n"
        << "    \"productionQueue\": [";
    for (size_t i = 0; i < gameProgressData_.productionQueue.size(); ++i) {
        oss << "\"" << escapeJsonStr(gameProgressData_.productionQueue[i]) << "\"";
        if (i + 1 < gameProgressData_.productionQueue.size()) oss << ",";
    }
    oss << "],\n"
        << "    \"turnNumber\":" << gameProgressData_.turnNumber << ",\n"
        << "    \"activeMissions\": [";
    for (size_t i = 0; i < gameProgressData_.activeMissions.size(); ++i) {
        oss << "\"" << escapeJsonStr(gameProgressData_.activeMissions[i]) << "\"";
        if (i + 1 < gameProgressData_.activeMissions.size()) oss << ",";
    }
    oss << "]\n"
        << "  }\n";

    oss << "}";
    return oss.str();
}

GameMemento GameMemento::fromJson(const std::string& jsonStr, int version, uint32_t checksum) {
    SimpleJsonParser parser(jsonStr);
    return parser.parseRoot(version, checksum);
}
