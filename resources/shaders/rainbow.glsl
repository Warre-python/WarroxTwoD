#type vertex
#version 330 core

layout (location = 0) in vec2 aPos;

out vec2 v_uv;

void main() {
    // Convert clip space (-1..1) to UV space (0..1)
    // Flip Y so 0.0 is top-left and 1.0 is bottom-right
    v_uv = vec2(
        aPos.x * 0.5 + 0.5,
        0.5 - aPos.y * 0.5
    );

    gl_Position = vec4(aPos, 0.0, 1.0);
}
#type fragment
#version 330 core

in vec2 v_uv;
out vec4 FragColor;

void main() {
    // Top-Left (0, 0)     -> vec3(0.0, 0.0, 0.0) -> Black (0, 0, 0)
    // Bottom-Right (1, 1) -> vec3(1.0, 1.0, 1.0) -> White (255, 255, 255)
    float r = 0;
    float g = 0;
    float b = v_uv.y /3;

    FragColor = vec4(r, g, b, 1.0);
}
