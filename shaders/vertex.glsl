#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec4 vertexColor;
uniform mat4 mvp;
out vec2 uv;
out vec2 world;
out vec4 tint;
void main()
{
    uv = vertexTexCoord;
    world = vertexPosition.xy;
    tint = vertexColor;
    gl_Position = mvp * vec4(vertexPosition, 1.0);
}