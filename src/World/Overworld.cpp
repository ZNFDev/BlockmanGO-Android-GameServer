#include "Overworld.h"
#include "noise/Notch.h"
#include "noise/Perlin.h"
#include "noise/PerlinNoise.h"
#include <algorithm>
#include <cmath>

#define AIR   0
#define STONE 1
#define GRASS 2
#define DIRT  3
#define WATER 9
#define BEDROCK 7

constexpr int SEA_LEVEL = 63;
constexpr int MIN_HEIGHT = 5;
constexpr int MAX_HEIGHT = 120;
constexpr double CAVE_SCALE_XZ = 1.0 / 48.0;
constexpr double CAVE_SCALE_Y  = 1.0 / 32.0;
constexpr double CAVE_THRESHOLD = 0.55;
constexpr double SURFACE_CAVE_SCALE = 1.0 / 96.0;
constexpr double SURFACE_CAVE_THRESHOLD = 0.62;
constexpr double TREE_NOISE_SCALE = 1.0 / 64.0;

void replaceSurfaceBlocks(Chunk& chunk, int cx, int cz);
void generateTerrainBeta173(Chunk& chunk, int cx, int cz);
void placeTree(Chunk& chunk, int x, int y, int z);
// C++11 兼容的 clamp 函数
template<typename T>
const T& clamp(const T& value, const T& low, const T& high) {
    return (value < low) ? low : (value > high) ? high : value;
}


Overworld::Overworld(const Seed& seed)
    : seed(seed)
    , random(static_cast<uint64_t>(seed.getValue()))
    , primary(random, 16)
    , secondary(random, 16)
    , tertiary(random, 8)
    , minor(random, 4)
    , major(random, 4)
    , one(random, 10)
    , two(random, 16)
    , three(random, 8)
    , terrainNoise(seed.getValue(), 4) {
}

Chunk Overworld::generateChunk(int cx, int cz) {
    Chunk chunk(cx, cz);
    
    generateTerrainBeta173(chunk, cx, cz);
    carveCaves(chunk, cx, cz);
    
    return chunk;
}

void placeTree(Chunk& chunk, int x, int y, int z) {
    int height = 4 + (rand() % 3);

    for (int i = 0; i < height; i++)
        chunk.setBlock(x, y + i, z, 17); // LOG

    for (int dx = -2; dx <= 2; dx++)
    for (int dz = -2; dz <= 2; dz++)
    for (int dy = -1; dy <= 2; dy++) {
        if (abs(dx) + abs(dz) < 4)
            chunk.setBlock(x + dx, y + height + dy, z + dz, 18); // LEAVES
    }
}

void Overworld::generateTerrainBeta173(Chunk& chunk, int cx, int cz) {
    for (int x = 0; x < 16; x++) {
        for (int z = 0; z < 16; z++) {

            int worldX = cx * 16 + x;
            int worldZ = cz * 16 + z;

            // ---- CONTINENTALNESS (large scale land/ocean) ----
            double continentalness =
                terrainNoise.noise2D(worldX, worldZ, 1.0 / 1024.0);
            // range ~[-1,1]

            // ---- EROSION (smooth vs rough terrain) ----
            double erosion =
                terrainNoise.noise2D(worldX, worldZ, 1.0 / 256.0);
            erosion = (erosion + 1.0) * 0.5; // -> [0,1]

            // ---- PEAKS & VALLEYS (mountains) ----
            double peaks =
                terrainNoise.noise2D(worldX, worldZ, 1.0 / 128.0);
            peaks = std::abs(peaks); // sharp ridges

            // ---- BASE HEIGHT ----
            double baseHeight =
                terrainNoise.noise2D(worldX, worldZ, 1.0 / 64.0) * 8.0;

            // ---- COMBINE ----
            double height =
                SEA_LEVEL
                + continentalness * 25.0        // continents
                + baseHeight                    // small hills
                + peaks * 30.0 * erosion;       // mountains reduced by erosion

            int surfaceY = (int)clamp(height, (double)MIN_HEIGHT, (double)MAX_HEIGHT);

            // ---- BLOCK PLACEMENT ----
            for (int y = 0; y < 128; y++) {
                int block;

                if (y == 0) {
                    block = BEDROCK;
                }
                else if (y < surfaceY - 4) {
                    block = STONE;
                }
                else if (y < surfaceY - 1) {
                    block = DIRT;
                }
                else if (y == surfaceY) {
                    block = GRASS;
                }
                else if (y < SEA_LEVEL) {
                    block = WATER;
                }
                else {
                    block = AIR;
                }

                chunk.setBlock(x, y, z, block);
            }
            
            // FEATURES
            // TREES
            /*double treeNoise = terrainNoise.noise2D(worldX, worldZ, TREE_NOISE_SCALE);
            if (treeNoise > 0.45 && surfaceY > SEA_LEVEL + 1) {
                placeTree(chunk, x, surfaceY + 1, z);
            }
            // GRASS
            double grassNoise = terrainNoise.noise2D(worldX, worldZ, 1.0 / 16.0);
            if (grassNoise > 0.2 && rand() % 3 == 0) {
                chunk.setBlock(x, surfaceY + 1, z, 31); // TALL GRASS
            }*/
        }
    }
}

void Overworld::carveCaves(Chunk& chunk, int cx, int cz) {
    for (int x = 0; x < 16; x++) {
        for (int z = 0; z < 16; z++) {

            int worldX = cx * 16 + x;
            int worldZ = cz * 16 + z;

            for (int y = 5; y < 120; y++) {

                int block = chunk.getBlock(x, y, z);
                if (block != STONE && block != DIRT)
                    continue;

                // 3D cave noise
                double n = terrainNoise.noise3D(
                    worldX * CAVE_SCALE_XZ,
                    y * CAVE_SCALE_Y,
                    worldZ * CAVE_SCALE_XZ,
                    1.0
                );

                // bedrock fade
                double bedrockFade = clamp((double)(y - 5) / 10.0, 0.0, 1.0);

                double caveValue = n * bedrockFade;

                // allow caves to reach surface sometimes
                double surfaceNoise = terrainNoise.noise2D(
                    worldX, worldZ, SURFACE_CAVE_SCALE
                );
                
                // boost caves near cliffs / mountains
                double entranceBias = clamp(surfaceNoise * 0.6 + 0.4, 0.0, 1.0);
                
                // fade ONLY slightly near surface
                double surfaceFade = clamp((double)(y - 10) / 20.0, 0.2, 1.0);
                
                caveValue *= surfaceFade * entranceBias;
                
                if (caveValue > CAVE_THRESHOLD ||
                   (y > 50 && caveValue > SURFACE_CAVE_THRESHOLD)) {
                    chunk.setBlock(x, y, z, AIR);
                }
            }
        }
    }
}

void Overworld::replaceSurfaceBlocks(Chunk& chunk, int cx, int cz) {
    constexpr int SEA_LEVEL = 63;
    
    for (int x = 0; x < 16; x++) {
        for (int z = 0; z < 16; z++) {
            int worldX = cx * 16 + x;
            int worldZ = cz * 16 + z;
            
            double sandNoise = one.noise_2d(worldX, worldZ, 1.0 / 32.0);
            bool placeSand = sandNoise > 0.0;
            
            int topY = -1;
            for (int y = 127; y >= 0; y--) {
                if (chunk.getBlock(x, y, z) == 1) {
                    topY = y;
                    break;
                }
            }
            
            if (topY == -1) continue;
            
            if (topY >= SEA_LEVEL) {
                if (placeSand && topY <= SEA_LEVEL + 2) {
                    for (int y = topY; y >= topY - 3 && y >= 0; y--) {
                        if (chunk.getBlock(x, y, z) == 1) {
                            chunk.setBlock(x, y, z, 12);
                        }
                    }
                } else {
                    chunk.setBlock(x, topY, z, 2);
                    
                    int dirtDepth = 4;
                    for (int y = topY - 1; y >= topY - dirtDepth && y >= 0; y--) {
                        if (chunk.getBlock(x, y, z) == 1) {
                            chunk.setBlock(x, y, z, 3);
                        }
                    }
                }
            } else {
                for (int y = topY; y >= topY - 3 && y >= 0; y--) {
                    if (chunk.getBlock(x, y, z) == 1) {
                        chunk.setBlock(x, y, z, 12);
                    }
                }
                
                for (int y = topY + 1; y <= SEA_LEVEL; y++) {
                    if (chunk.getBlock(x, y, z) == 0) {
                        chunk.setBlock(x, y, z, 9);
                    }
                }
            }
            
            chunk.setBlock(x, 0, z, 7);
            
            Random r = seed.randomWithValue(worldX, worldZ);
            for (int y = 1; y <= 4; y++) {
                if (r.next_u32(y + 1) == 0) {
                    chunk.setBlock(x, y, z, 7);
                }
            }
        }
    }
}