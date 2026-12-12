#type vertex
#version 330 core

layout (location = 0) in vec2 aPos;

out vec4 v_Color;

uniform mat4 projection = mat4(1.0);
uniform mat4 view = mat4(1.0);
uniform mat4 model = mat4(1.0);
uniform vec4 aColor = vec4(1.0);

void main() {
    gl_Position = projection * view * model * vec4(aPos, 0.0, 1.0);
    v_Color = aColor;
}

#type fragment
#version 330 core

in vec4 v_Color;
out vec4 FragColor;

uniform sampler2D ourTexture;

void main() {
    FragColor = v_Color;
}