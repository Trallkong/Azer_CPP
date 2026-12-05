#version 450

layout(location = 0) out vec4 outColor;

void main() {
    // 输出固定纯红色 (R, G, B, A)
    outColor = vec4(1.0, 0.2, 0.2, 1.0);
}