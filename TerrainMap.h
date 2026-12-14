#pragma once
#include <vector>
#include <memory>
#include <utility>
#include "Terrain.h"
#include "NeutralObject.h"
#include "ILogger.h"
#include "GameMemento.h"

struct Cell {
    std::unique_ptr<Terrain> terrain;
    std::shared_ptr<NeutralObject> object;
};

class TerrainMap {
private:
    int width_, height_;
    std::vector<std::vector<Cell>> map_;
    std::shared_ptr<ILogger> logger_;

public:
    TerrainMap(int w, int h);
    void setLogger(std::shared_ptr<ILogger> logger);

    ~TerrainMap() = default;
    TerrainMap(const TerrainMap& other);
    TerrainMap& operator=(const TerrainMap& other);
    TerrainMap(TerrainMap&& other) noexcept;
    TerrainMap& operator=(TerrainMap&& other) noexcept;

    void setTerrain(int x, int y, std::unique_ptr<Terrain> t);
    void setObject(int x, int y, std::shared_ptr<NeutralObject> obj);

    TerrainProxy* getTerrainAt(int x, int y) const;
    std::shared_ptr<NeutralObject> getNeutralObjectAt(int x, int y) const;
    int getTerrainCodeAt(int x, int y) const;

    void restoreFromMemento(const MapData& mapData, const std::vector<NeutralObjectData>& objectsData);

    int getWidth() const { return width_; }
    int getHeight() const { return height_; }
    bool isValidCoord(int x, int y) const { return x >= 0 && x < width_ && y >= 0 && y < height_; }

    class Iterator {
    private:
        const TerrainMap* map_;
        int x_, y_;
        void advance();
    public:
        Iterator(const TerrainMap* map, int x, int y) : map_(map), x_(x), y_(y) { advance(); }
        bool operator!=(const Iterator& other) const { return x_ != other.x_ || y_ != other.y_; }
        Iterator& operator++() { x_++; advance(); return *this; }
        std::pair<int, int> operator*() const { return {x_, y_}; }
    };

    Iterator begin() const { return Iterator(this, 0, 0); }
    Iterator end() const { return Iterator(this, 0, height_); }
};
