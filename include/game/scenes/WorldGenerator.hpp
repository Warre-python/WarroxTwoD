#pragma once
#include <vector>
#include <string>
#include <memory>
#include "engine/Scene.hpp"
#include "engine/TileMesh.hpp"
#include "game/scenes/Level.hpp"
#include "game/scenes/WorldStructs.hpp"

class WorldGenerator {
public:
    

    // Generates a 2D world grid based on a repeating pattern string
    std::vector<std::vector<int>> generateWorld(int width, int height, const std::string& pattern) {
        std::vector<std::vector<int>> world(height, std::vector<int>(width, 0));
        if (pattern.empty()) return world;

        int patternIndex = 0;
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                char currentTile = pattern[patternIndex % pattern.size()];
                world[y][x] = charToBlockId(currentTile);
                patternIndex++;
            }
        }
        return world;
    }

    // Generates a 2D world grid from a multi-row ASCII level map ('.' or ' ' = empty)
    std::vector<std::vector<int>> generateFromMap(const std::vector<std::string>& map) {
        std::vector<std::vector<int>> world;
        world.reserve(map.size());
        for (const auto& row : map) {
            std::vector<int> gridRow;
            gridRow.reserve(row.size());
            for (char c : row) {
                gridRow.push_back(charToBlockId(c));
            }
            world.push_back(std::move(gridRow));
        }
        return world;
    }

    std::vector<std::vector<int>> generateFromLevel(const Level& level) {
        return generateFromMap(level.map);
    }

    // Spawns all non-zero tiles from a grid into the given scene
    void spawnWorld(Scene& scene,
                    const std::vector<std::vector<int>>& grid,
                    const std::shared_ptr<Material>& material,
                    float tileSize = 100.0f,
                    const std::shared_ptr<Material>& debugMat = nullptr) {
        for (size_t y = 0; y < grid.size(); ++y) {
            float worldY = static_cast<float>(grid.size() - 1 - y) * tileSize;
            for (size_t x = 0; x < grid[y].size(); ++x) {
                int blockID = grid[y][x];
                if (blockID == 0) continue;

                auto tileMesh = createTileMesh(blockID, 16, 16);
                auto tileObject = std::make_shared<GameObject>(tileMesh, material);
                tileObject->transform.setPosition(glm::vec2(static_cast<float>(x) * tileSize, worldY));
                tileObject->transform.setScale(tileSize);
                tileObject->debugMaterial = debugMat;
                scene.addObject(tileObject);
            }
        }
    }

    void spawnLevel(Scene& scene,
                    const Level& level,
                    const std::shared_ptr<Material>& material,
                    const std::shared_ptr<Material>& debugMat = nullptr) {
        auto grid = generateFromLevel(level);
        spawnWorld(scene, grid, material, level.tileSize, debugMat);
    }

private:
    static int charToBlockId(char c) {
        switch (c) {
        case '.':
        case ' ': return 0;

        // Plains
        case 'g': return Blocks::Plains::Grass;
        case 'd': return Blocks::Plains::Dirt;
        case 's': return Blocks::Plains::Stone1;
        case 'S': return Blocks::Plains::Stone2;
        case '[': return Blocks::Plains::BridgeLeft;
        case '=': return Blocks::Plains::BridgeMiddle;
        case ']': return Blocks::Plains::BridgeRight;
        case '?': return Blocks::Plains::Question;
        case '!': return Blocks::Plains::Exclemation;

        // Desert
        case 'a': return Blocks::Desert::Sand;
        case 'D': return Blocks::Desert::Grass1;
        case 'e': return Blocks::Desert::Stone1;
        case 'E': return Blocks::Desert::Stone2;
        case '<': return Blocks::Desert::BridgeLeft;
        case '-': return Blocks::Desert::BridgeMiddle;
        case '>': return Blocks::Desert::BridgeRight;
        case 'q': return Blocks::Desert::Question;

        // Gold
        case 'G': return Blocks::Gold::Grass;
        case 'o': return Blocks::Gold::Dirt;
        case 'O': return Blocks::Gold::Stone1;
        case '(': return Blocks::Gold::BridgeLeft;
        case '_': return Blocks::Gold::BridgeMiddle;
        case ')': return Blocks::Gold::BridgeRight;
        case 'Q': return Blocks::Gold::Question;

        // Snow
        case 'n': return Blocks::Snow::SnowIce;
        case 'i': return Blocks::Snow::Ice;
        case 'w': return Blocks::Snow::Dirt;
        case 'W': return Blocks::Snow::SnowStone;
        case 'I': return Blocks::Snow::Exclemation;

        default:  return Blocks::Plains::Dirt;
        }
    }
};
