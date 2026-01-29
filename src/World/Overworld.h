#pragma once

#include "ChunkProvider.h"
#include "Chunk.h"
#include "Octaves.h"
#include "Random.h"
#include "Seed.h"
#include "noise/PerlinNoise.h"

class Notch;
class Perlin;
//class PerlinNoise;

class Overworld {
public:
    explicit Overworld(const Seed& seed);
    
    Chunk generateChunk(int cx, int cz);
    
private:
    void carveCaves(Chunk& chunk, int cx, int cz);
    void replaceSurfaceBlocks(Chunk& chunk, int cx, int cz);
    void generateTerrainBeta173(Chunk& chunk, int cx, int cz);
    PerlinNoise terrainNoise;
    
    Seed seed;
    Random random;
    Octaves<Notch> primary;
    Octaves<Notch> secondary;
    Octaves<Notch> tertiary;
    Octaves<Notch> minor;
    Octaves<Notch> major;
    Octaves<Perlin> one;
    Octaves<Perlin> two;
    Octaves<Perlin> three;
};