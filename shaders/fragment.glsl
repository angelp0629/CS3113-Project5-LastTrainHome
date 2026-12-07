#version 330

uniform sampler2D texture0;
uniform vec2 lightPosition;
uniform float ambient;
uniform float lightRadius;

in vec2 uv;
in vec2 world;
in vec4 tint;
out vec4 finalColor;

void main()
{
    vec4 pixel = texture(texture0, uv) * tint;
    float distanceFromNico = distance(world, lightPosition);
    float brightness = ambient;

    if (distanceFromNico < lightRadius)
    {
        float edge = smoothstep(10.0, lightRadius, distanceFromNico);
        brightness = mix(1.0, ambient, edge);
    }

    finalColor = vec4(pixel.rgb * brightness, pixel.a);
}