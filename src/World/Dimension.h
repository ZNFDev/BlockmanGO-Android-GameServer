#pragma once

#include "ChunkManager.h"

class World;

template<typename T>
class Dimension {
public:
    explicit Dimension(const World* world);

    Chunk generateChunk(int cx, int cz) {
        return manager.generateChunk(cx, cz);
    }

private:
    const World* world;
    ChunkManager<T> manager;
};