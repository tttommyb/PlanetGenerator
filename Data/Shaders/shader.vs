#version 330 core
layout(location = 0) in vec3 aPos; 
layout(location = 1) in vec3 aColour;

out vec3 colour;
out vec3 vWorldPos;
out vec3 vNormal;
out float height;
out float vRadius;
out float oceanDepth;
out vec3 viewPos;
out float heightScale;

uniform float yOffset;
uniform float xOffset;
uniform float radius;

uniform vec3 cameraPosition;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float uNoiseScale;
uniform float uHeightScale;
uniform int uOctaves;
uniform float uPersistance;
uniform float uLacunarity;
uniform float uOceanLevel;
uniform float uBaseFrequency;
uniform float uBaseAmplitude;

float hash(vec3 p) {
    return fract(sin(dot(p, vec3(12.9898, 78.233, 45.164))) * 10202);
}


float valueNoise(vec3 p) {
    vec3 i = floor(p);
    vec3 f = fract(p);

    float n000 = hash(i + vec3(0,0,0));
    float n100 = hash(i + vec3(1,0,0));
    float n010 = hash(i + vec3(0,1,0));
    float n110 = hash(i + vec3(1,1,0));
    float n001 = hash(i + vec3(0,0,1));
    float n101 = hash(i + vec3(1,0,1));
    float n011 = hash(i + vec3(0,1,1));
    float n111 = hash(i + vec3(1,1,1));

    vec3 u = f * f * (3.0 - 2.0 * f); // smoothstep

    float nx00 = mix(n000, n100, u.x);
    float nx01 = mix(n001, n101, u.x);
    float nx10 = mix(n010, n110, u.x);
    float nx11 = mix(n011, n111, u.x);

    float nxy0 = mix(nx00, nx10, u.y);
    float nxy1 = mix(nx01, nx11, u.y);

    return mix(nxy0, nxy1, u.z);
}

float fbm(vec3 p) {
    float value = 0.0;
    float amplitude = uBaseAmplitude;
    float frequency = uBaseFrequency;

    for (int i = 0; i < uOctaves; i++) {
        value += amplitude * valueNoise(p * frequency);
        frequency *= uLacunarity;
        amplitude *= uPersistance;
    }

    return value;
}


void main()
{
    vec3 safeNormal = normalize(aPos + 0.0001); // avoid zero-length


    float rawHeight = fbm(aPos * uNoiseScale);
    height = pow(rawHeight, 3.0) * uHeightScale; 

    heightScale = uHeightScale;

    float surfaceRadius = radius + height;
    float oceanRadius = radius + uOceanLevel;

    float finalRadius = max(oceanRadius , surfaceRadius);
    vWorldPos = normalize(aPos) * finalRadius;


    //Normal
    float eps = 0.001;

    vec3 pX = normalize(aPos + vec3(eps, 0, 0));
    vec3 pY = normalize(aPos + vec3(0, eps, 0));
    float hX = pow(fbm(pX * uNoiseScale), 3.0) * uHeightScale;
    float hY = pow(fbm(pY * uNoiseScale), 3.0) * uHeightScale;
    vec3 posX = pX * (radius + hX);
    vec3 posY = pY * (radius + hY);
    vec3 tX = posX - vWorldPos;
    vec3 tY = posY - vWorldPos;
    vNormal = normalize(cross(tX, tY));


    colour = aColour;
    vRadius = radius;
    oceanDepth = pow(oceanRadius - surfaceRadius, 1.25);
    viewPos = cameraPosition;


    gl_Position = projection * view * model * vec4(vWorldPos, 1.0);
   
    
    
}



