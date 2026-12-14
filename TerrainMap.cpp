#include "TerrainMap.h"
#include <sstream>
#include <stdexcept>

TerrainMap::TerrainMap(int w, int h) : width_(w), height_(h), logger_(nullptr) {
    map_.resize(h);
    for (int i = 0; i < h; i++) map_[i].resize(w);
}

void TerrainMap::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

TerrainMap::TerrainMap(const TerrainMap& other)
    : width_(other.width_), height_(other.height_), logger_(other.logger_) {
    map_.resize(height_);
    for (int i = 0; i < height_; i++) {
        map_[i].resize(width_);
        for (int j = 0; j < width_; j++) {
            if (other.map_[i][j].terrain) {
                map_[i][j].terrain = other.map_[i][j].terrain->clone();
            }
            map_[i][j].object = other.map_[i][j].object;
        }
    }
}

TerrainMap& TerrainMap::operator=(const TerrainMap& other) {
    if (this != &other) {
        TerrainMap temp(other);
        std::swap(width_, temp.width_);
        std::swap(height_, temp.height_);
        std::swap(map_, temp.map_);
        std::swap(logger_, temp.logger_);
    }
    return *this;
}

TerrainMap::TerrainMap(TerrainMap&& other) noexcept
    : width_(other.width_), height_(other.height_), map_(std::move(other.map_)), logger_(std::move(other.logger_)) {
    other.width_ = 0;
    other.height_ = 0;
}

TerrainMap& TerrainMap::operator=(TerrainMap&& other) noexcept {
    if (this != &other) {
        width_ = other.width_;
        height_ = other.height_;
        map_ = std::move(other.map_);
        logger_ = std::move(other.logger_);
        other.width_ = 0;
        other.height_ = 0;
    }
    return *this;
}

void TerrainMap::setTerrain(int x, int y, std::unique_ptr<Terrain> t) {
    if (x >= 0 && x < width_ && y >= 0 && y < height_) {
        map_[y][x].terrain = std::move(t);
        if (logger_) {
            std::ostringstream oss;
            oss << "установлен ландшафт на клетке (" << x << "," << y << ")";
            logger_->log(LogEvent("INFO", "ENV", oss.str()));
        }
    }
}

void TerrainMap::setObject(int x, int y, std::shared_ptr<NeutralObject> obj) {
    if (x >= 0 && x < width_ && y >= 0 && y < height_) {
        map_[y][x].object = obj;
        if (logger_ && obj) {
            std::ostringstream oss;
            oss << "размещён объект " << *obj << " на клетке (" << x << "," << y << ")";
            logger_->log(LogEvent("INFO", "ENV", oss.str()));
        }
    }
}

TerrainProxy* TerrainMap::getTerrainAt(int x, int y) const {
    if (x >= 0 && x < width_ && y >= 0 && y < height_ && map_[y][x].terrain) return new TerrainProxy(map_[y][x].terrain.get());
    return nullptr;
}

std::shared_ptr<NeutralObject> TerrainMap::getNeutralObjectAt(int x, int y) const {
    if (x >= 0 && x < width_ && y >= 0 && y < height_) return map_[y][x].object;
    return nullptr;
}

int TerrainMap::getTerrainCodeAt(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_ || !map_[y][x].terrain) {
        return 0;
    }
    const Terrain* t = map_[y][x].terrain.get();
    if (dynamic_cast<const Forest*>(t)) return 1;
    if (dynamic_cast<const Swamp*>(t)) return 2;
    if (dynamic_cast<const Mountains*>(t)) return 3;
    return 0;
}

void TerrainMap::restoreFromMemento(const MapData& mapData, const std::vector<NeutralObjectData>& objectsData) {
    std::vector<std::vector<Cell>> newGrid(mapData.height);
    for (int y = 0; y < mapData.height; ++y) {
        newGrid[y].resize(mapData.width);
        for (int x = 0; x < mapData.width; ++x) {
            int code = mapData.terrainTypes[y][x];
            if (code == 0) {
                newGrid[y][x].terrain = nullptr;
            } else if (code == 1) {
                newGrid[y][x].terrain = std::make_unique<Forest>();
            } else if (code == 2) {
                newGrid[y][x].terrain = std::make_unique<Swamp>();
            } else if (code == 3) {
                newGrid[y][x].terrain = std::make_unique<Mountains>();
            } else {
                throw std::runtime_error("Неизвестный код ландшафта в файле сохранения: " + std::to_string(code));
            }
        }
    }

    for (const auto& objData : objectsData) {
        if (objData.x < 0 || objData.x >= mapData.width || objData.y < 0 || objData.y >= mapData.height) {
            throw std::runtime_error("Координаты нейтрального объекта выходят за пределы карты");
        }
        std::shared_ptr<NeutralObject> obj;
        if (objData.type == "treasure_chest") obj = std::make_shared<TreasureChest>();
        else if (objData.type == "trap") obj = std::make_shared<Trap>();
        else if (objData.type == "altar") obj = std::make_shared<Altar>();
        else if (objData.type == "energy_source") obj = std::make_shared<EnergySource>();
        else throw std::runtime_error("Неизвестный тип нейтрального объекта в файле сохранения: " + objData.type);

        newGrid[objData.y][objData.x].object = std::move(obj);
    }

    width_ = mapData.width;
    height_ = mapData.height;
    map_ = std::move(newGrid);
}

void TerrainMap::Iterator::advance() {
    while (y_ < map_->height_) {
        if (x_ >= map_->width_) { x_ = 0; y_++; }
        else if (map_->map_[y_][x_].terrain || map_->map_[y_][x_].object) return;
        else x_++;
    }
}
