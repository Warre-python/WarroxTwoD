#include "engine/Shader.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

Shader::Shader(const std::string& filePath, ShaderType type) {
    load(filePath, type);
}

Shader::~Shader() {
    if (rendererID != 0) {
        if (glfwGetCurrentContext() != nullptr) {
            glDeleteProgram(rendererID);
        }
        rendererID = 0;
    }
}

void Shader::load(const std::string& path, ShaderType type) {
    if (rendererID != 0) {
        glDeleteProgram(rendererID);
        rendererID = 0;
        uniformLocationCache.clear();
    }

    this->filePath = path;
    this->shaderType = type;

    std::cout << "[Shader] Loading shader from: " << path << std::endl;
    auto shaderSources = parseShader(path);

    std::cout << "[Shader] Parsed shader sources: ";
    for (const auto& [type, source] : shaderSources) {
        std::string typeName = (type == GL_VERTEX_SHADER) ? "Vertex" : (type == GL_FRAGMENT_SHADER ? "Fragment" : "Compute");
        std::cout << typeName << "(" << source.length() << " chars) ";
    }
    std::cout << std::endl;

    createProgram(shaderSources);
}

void Shader::bind() const {
    if (rendererID == 0) {
        std::cerr << "[Shader Warning] Attempt to bind shader with invalid program ID (0). Shader failed to compile/link: " << filePath << std::endl;
        return;
    }
    glUseProgram(rendererID);
}

void Shader::unbind() const {
    glUseProgram(0);
}

// Stuur de Compute Shader aan
void Shader::dispatch(unsigned int numGroupsX, unsigned int numGroupsY, unsigned int numGroupsZ) const {
    bind();
    glDispatchCompute(numGroupsX, numGroupsY, numGroupsZ);
    glMemoryBarrier(GL_ALL_BARRIER_BITS); // Zorg dat de data gesynchroniseerd is voor de rest van de pipeline
}

// 1. Parse het bestand en splits het op basis van #type
std::unordered_map<unsigned int, std::string> Shader::parseShader(const std::string& path) {
    std::ifstream stream(path);
    if (!stream.is_open()) {
        std::cerr << "[Shader Fout] Kon bestand niet openen: " << path << std::endl;
        return {};
    }

    std::cout << "[Shader::parseShader] File opened successfully: " << path << std::endl;

    std::unordered_map<unsigned int, std::stringstream> shaderStreams;
    std::string line;
    unsigned int currentType = shaderType;
    int lineCount = 0;

    while (std::getline(stream, line)) {
        lineCount++;

        // Trim eventuele '\r' carriage return aan het eind (handig voor Windows line endings)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        // Controleer of de regel een #type specificatie bevat
        if (line.rfind("#type", 0) == 0 || line.find("#type") != std::string::npos) {
            std::cout << "[Shader::parseShader] Found #type directive at line " << lineCount << ": " << line << std::endl;

            if (line.find("vertex") != std::string::npos) {
                currentType = GL_VERTEX_SHADER;
                std::cout << "[Shader::parseShader] Switching to Vertex shader mode" << std::endl;
            } else if (line.find("fragment") != std::string::npos || line.find("pixel") != std::string::npos) {
                currentType = GL_FRAGMENT_SHADER;
                std::cout << "[Shader::parseShader] Switching to Fragment shader mode" << std::endl;
            } else if (line.find("compute") != std::string::npos) {
                currentType = GL_COMPUTE_SHADER;
                std::cout << "[Shader::parseShader] Switching to Compute shader mode" << std::endl;
            }
            continue; // Sla de #type regel zelf over zodat GLSL compiler niet klaagt
        }

        if (currentType != 0) {
            shaderStreams[currentType] << line << '\n';
        }
    }

    std::cout << "[Shader::parseShader] Total lines read: " << lineCount << std::endl;

    std::unordered_map<unsigned int, std::string> shaderSources;
    for (auto& [type, ss] : shaderStreams) {
        shaderSources[type] = ss.str();
    }

    return shaderSources;
}

// 2. Compileer de losse shader stages
unsigned int Shader::compileShader(unsigned int type, const std::string& source) {
    std::string typeName = (type == GL_VERTEX_SHADER) ? "Vertex" : (type == GL_FRAGMENT_SHADER ? "Fragment" : "Compute");

    if (source.empty()) {
        std::cerr << "[Shader::compileShader] WARNING: " << typeName << " shader source is EMPTY!" << std::endl;
        return 0;
    }

    std::cout << "[Shader::compileShader] Compiling " << typeName << " shader (" << source.length() << " chars)" << std::endl;

    unsigned int id = glCreateShader(type);

    // CHECK IF SHADER CREATION FAILED!
    if (id == 0) {
        std::cerr << "[Shader::compileShader] CRITICAL: glCreateShader returned 0 for " << typeName << " shader!" << std::endl;
        std::cerr << "                          This usually means no OpenGL context is active." << std::endl;
        return 0;
    }

    const char* src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE) {
        int length = 0;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        std::vector<char> message(length > 0 ? length : 1);
        glGetShaderInfoLog(id, length, &length, message.data());

        std::cerr << "[Shader Compileer Fout] Fout in " << typeName << " shader (" << filePath << ")!" << std::endl;
        std::cerr << message.data() << std::endl;

        glDeleteShader(id);
        return 0;
    }

    std::cout << "[Shader::compileShader] " << typeName << " shader compiled successfully (ID: " << id << ")" << std::endl;
    return id;
}

// 3. Link alle gecompileerde shaders aan elkaar tot één programma
void Shader::createProgram(const std::unordered_map<unsigned int, std::string>& shaderSources) {
    if (shaderSources.empty()) {
        std::cerr << "[Shader Fout] Geen shader stages gevonden in: " << filePath << std::endl;
        std::cerr << "              Zorg ervoor dat het shaderbestand secties heeft met bijv. '#type vertex' en '#type fragment' (of compute)" << std::endl;
        rendererID = 0;
        return;
    }

    auto stages = shaderSources;

    // OpenGL vereist dat compute shaders in hun eigen programma draaien
    if (stages.find(GL_COMPUTE_SHADER) != stages.end() && stages.size() > 1) {
        std::cerr << "[Shader Warning] Compute shader gevonden samen met andere stages in: " << filePath << std::endl;
        std::cerr << "                 Compute shaders moeten in een apart bestand staan. Compute stage overgeslagen." << std::endl;
        stages.erase(GL_COMPUTE_SHADER);
    }

    unsigned int program = glCreateProgram();
    std::vector<unsigned int> compiledShaders;

    for (const auto& [type, source] : stages) {
        if (source.empty()) {
            std::cerr << "[Shader Warning] Lege source voor stage " << type << " in: " << filePath << std::endl;
            continue;
        }
        unsigned int shader = compileShader(type, source);
        if (shader != 0) {
            glAttachShader(program, shader);
            compiledShaders.push_back(shader);
        }
    }

    if (compiledShaders.empty()) {
        std::cerr << "[Shader Fout] Geen shaders succesvol gecompileerd, linken overgeslagen voor: " << filePath << std::endl;
        glDeleteProgram(program);
        rendererID = 0;
        return;
    }

    glLinkProgram(program);

    int isLinked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &isLinked);
    if (isLinked == GL_FALSE) {
        int length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        std::vector<char> message(length > 0 ? length : 1);
        glGetProgramInfoLog(program, length, &length, message.data());
        std::cerr << "[Shader Link Fout] Programma linken mislukt voor: " << filePath << std::endl;
        std::cerr << message.data() << std::endl;
        glDeleteProgram(program);
        rendererID = 0;
        return;
    }

 

    // Na het linken kunnen de losse shaders losgekoppeld en verwijderd worden
    for (unsigned int shader : compiledShaders) {
        glDetachShader(program, shader);
        glDeleteShader(shader);
    }

    rendererID = program;
}

// --- Uniform Utilities ---
int Shader::getUniformLocation(const std::string& name) {
    if (rendererID == 0) return -1;

    auto it = uniformLocationCache.find(name);
    if (it != uniformLocationCache.end()) {
        return it->second;
    }

    int location = glGetUniformLocation(rendererID, name.c_str());
    uniformLocationCache[name] = location;
    return location;
}

void Shader::setInt(const std::string& name, int value) {
    int location = getUniformLocation(name);
    if (location != -1) glUniform1i(location, value);
}

void Shader::setFloat(const std::string& name, float value) {
    int location = getUniformLocation(name);
    if (location != -1) glUniform1f(location, value);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) {
    int location = getUniformLocation(name);
    if (location != -1) glUniform3f(location, value.x, value.y, value.z);
}

void Shader::setVec4(const std::string& name, const glm::vec4& value) {
    int location = getUniformLocation(name);
    if (location != -1) glUniform4f(location, value.x, value.y, value.z, value.w);
}

void Shader::setMat4(const std::string& name, const glm::mat4& matrix) {
    int location = getUniformLocation(name);
    if (location != -1) glUniformMatrix4fv(location, 1, GL_FALSE, &matrix[0][0]);
}
