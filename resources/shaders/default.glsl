#type vertex
#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 v_uv;

uniform mat4 projection = mat4(1.0);
uniform mat4 view = mat4(1.0);
uniform mat4 model = mat4(1.0);

void main() {
    gl_Position = projection * view * model * vec4(aPos, 0.0, 1.0);
    v_uv = aTexCoord;
}

#type fragment
#version 330 core

in vec2 v_uv;
out vec4 FragColor;

uniform sampler2D ourTexture;

void main() {
    vec4 texColor = texture(ourTexture, v_uv);
    if (texColor.a < 0.1)
        discard;
    FragColor = texColor;
}