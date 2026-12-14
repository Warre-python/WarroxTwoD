#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <glm/glm.hpp>
#include <nlohmann/json.hpp>

struct Level {
    std::string levelName = "Untitled";
    std::vector<std::string> map;
    float tileSize = 1.0f;
    glm::vec2 playerSpawn = glm::vec2(0.0f, 1.0f);

    bool loadFromFile(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Could not open level file: " << filepath << "\n";
            return false;
        }

        try {
            nlohmann::json j;
            file >> j;

            if (!j.is_object()) {
                std::cerr << "Level root must be a JSON object: " << filepath << "\n";
                return false;
            }

            levelName = j.value("levelName", "Untitled");
            tileSize = j.value("tileSize", 1.0f);

            if (j.contains("playerSpawn")) {
                const auto& spawn = j.at("playerSpawn");
                if (spawn.is_array() && spawn.size() >= 2) {
                    playerSpawn = glm::vec2(spawn[0].get<float>(), spawn[1].get<float>());
                } else if (spawn.is_object()) {
                    playerSpawn = glm::vec2(spawn.value("x", 0.0f), spawn.value("y", 1.0f));
                }
            }


            map.clear();
            if (j.contains("map") && j.at("map").is_array()) {
                map = j.at("map").get<std::vector<std::string>>();
            } else {
                std::cerr << "Level file missing 'map' array: " << filepath << "\n";
                return false;
            }

            return true;
        }
        catch (const nlohmann::json::exception& e) {
            std::cerr << "Level JSON Error (" << filepath << "): " << e.what() << "\n";
            return false;
        }
    }

    bool saveToFile(const std::string& filepath) const {
        std::ofstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Could not open level file for writing: " << filepath << "\n";
            return false;
        }

        nlohmann::json j;
        j["levelName"] = levelName;
        j["tileSize"] = tileSize;
        j["playerSpawn"] = { { "x", playerSpawn.x }, { "y", playerSpawn.y } };
        j["map"] = map;
        file << j.dump(2) << "\n";
        return true;
    }
};
