#type vertex
#version 330 core

layout (location = 0) in vec2 aPos;

uniform mat4 projection = mat4(1.0);
uniform mat4 view = mat4(1.0);
uniform mat4 model = mat4(1.0);

void main() {
    gl_Position = projection * view * model * vec4(aPos, 0.0, 1.0);
}

#type fragment
#version 330 core

out vec4 FragColor;

void main() {
    // Semi-transparent green (make sure GL_BLEND is enabled in your renderer)
    FragColor = vec4(1.0, 0.0, 0.0, 0.4);
}
