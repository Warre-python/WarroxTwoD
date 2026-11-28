#pragma once

#include <string>
#include <unordered_map>
#include <GLAD/glad.h>
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

enum ShaderType {
	NONE_SHADER = 0,
	VERTEX_SHADER = GL_VERTEX_SHADER,
	FRAGMENT_SHADER = GL_FRAGMENT_SHADER,
	COMPUTE_SHADER = GL_COMPUTE_SHADER
};

class Shader {
public:
    Shader() = default;
    Shader(const std::string& filePath, ShaderType type = NONE_SHADER);
    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;
    ~Shader();

    void load(const std::string& filePath, ShaderType type = NONE_SHADER);

    void bind() const;
    void unbind() const;

    // Utility functies om uniform variabelen te zetten
    void setInt(const std::string& name, int value);
    void setFloat(const std::string& name, float value);
    void setVec3(const std::string& name, const glm::vec3& value);
    void setVec4(const std::string& name, const glm::vec4& value);
    void setMat4(const std::string& name, const glm::mat4& matrix);

    // Specifiek voor Compute Shaders: start de compute thread groups
    void dispatch(unsigned int numGroupsX, unsigned int numGroupsY, unsigned int numGroupsZ) const;

    unsigned int getRendererID() const { return rendererID; }

private:
    unsigned int rendererID = 0;
    std::string filePath;
    ShaderType shaderType = NONE_SHADER;
    std::unordered_map<std::string, int> uniformLocationCache;

    // Helper functies voor het verwerken van het bestand
    std::unordered_map<unsigned int, std::string> parseShader(const std::string& filePath);
    unsigned int compileShader(unsigned int type, const std::string& source);
    void createProgram(const std::unordered_map<unsigned int, std::string>& shaderSources);
    int getUniformLocation(const std::string& name);
};
