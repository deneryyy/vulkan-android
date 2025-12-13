#version 450

layout(location = 0) in vec2 inPosition;
layout(location = 1) in vec3 inColor;

// Colour passed to the fragment shader
layout(location = 0) out vec3 fragColor;

// Uniform buffer containing an MVP matrix.
// Currently the vulkan backend only sets the rotation matix
// required to handle device rotation.
layout(binding = 0) uniform UniformBufferObject {
    mat4 MVP;
    mat4 model;
    mat4 view;
    mat4 proj;
    float move;
} ubo;

void main() {
    // gl_Position = ubo.MVP * ubo.proj * ubo.view * ubo.model * vec4(inPosition, 0.0, 1.0);
    gl_Position = ubo.MVP * ubo.proj * ubo.view * ubo.model * vec4(inPosition + ubo.move, 0.0, 1.0);
    fragColor = inColor;
}
