#pragma once
#include <string>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp> 

class Settings {
public:

    inline static bool debug_mode = false;
    inline static float zoom = 100.0f;

    // Load settings from disk once at startup
    static bool load(const std::string& filepath) {
        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Could not open config file: " << filepath << "\n";
            return false;
        }

        try {
            nlohmann::json j;
            file >> j;

            if (!j.is_object()) {
                std::cerr << "Config root must be a JSON object.\n";
                return false;
            }

            // .value() safely provides a fallback if the key is missing
            debug_mode = j.value("debug_mode", false);
            zoom = j.value("zoom", 100.0f);
            return true;
        }
        catch (const nlohmann::json::exception& e) {
            std::cerr << "JSON Error: " << e.what() << "\n";
            return false;
        }
    }

    static bool save(const std::string& filepath) {
        std::ofstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Could not open config file for writing: " << filepath << "\n";
            return false;
        }

        nlohmann::json j;
        j["debug_mode"] = debug_mode;
        j["zoom"] = zoom;
        file << j.dump(2) << "\n";
        return true;
    }
};
