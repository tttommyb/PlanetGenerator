#version 330 core
  // ---- Inputs ----
in vec3 vNormal;     // from vertex shader (normalized position)
in float height;     // height in range [-1, 1]
in vec3 colour;
in vec3 vWorldPos;
in float vRadius;
in float oceanDepth;
in vec3 viewPos;
in float heightScale;


uniform float uNoiseScale;
uniform float uHeightScale;
uniform int uOctaves;
uniform float uPersistance;
uniform float uLacunarity;
uniform float uOceanLevel;
uniform float uBaseFrequency;
uniform float uBaseAmplitude;

out vec4 FragColor;
uniform float alpha;
uniform float time;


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

    vec3 lightDir = normalize(vec3(0.0, 5.0, 5.0));

    
    // ---- Colours ----
    vec3 oceanDark = vec3(0.02, 0.08, 0.2);
    vec3 oceanLight = vec3(0.01, 0.46, 0.60);
    vec3 oceanBed = vec3(0.79, 0.72, 0.6);
    
    vec3 grassB = vec3(0.25, 0.65, 0.25);

    float patchScale = 0.1f; // bigger = larger patches
    float terrainNoise = fbm(vWorldPos * patchScale);

    vec3 grassCol = grassB * (0.8 + 0.2 * terrainNoise); // darker/lighter patches

    vec3 rockA = vec3(0.2, 0.2, 0.2);
    vec3 rockB = vec3(0.22, 0.22, 0.22);

   float rockNoise = fract(sin(dot(vWorldPos, vec3(12.9898,78.233,45.164))) * 43758.5453);
    rockNoise = rockNoise * 0.25 + 0.25;     // remap to [0,1]
    vec3 rockCol = mix(rockA, rockB, rockNoise);

    vec3 snow  = vec3(0.95);
  

    // ---- Normalize height correctly ----
   float h = clamp(height * 0.5 + 0.5, 0.0, 1.0);

    float depth01 = clamp(oceanDepth, 0.0, 1.0);
    float absorption = clamp(pow(depth01, 0.5),0.0 ,1.0);
    vec3 oceanColour = mix(oceanLight, oceanDark, 0.4);
    vec3 waterColour = mix(oceanBed, oceanColour, absorption);

   // [-1,1] → [0,1]

    // ---- Biome blending ----
    
    float grassBlend = smoothstep(0.2, 0.7, h - oceanDepth);
    float rockBlend  = smoothstep(0.7, 0.96, h);
    float snowBlend  = smoothstep(0.99, 1.0, h);


   
    vec3 col = waterColour;
    col = mix(col, grassCol, grassBlend);
    col = mix(col, rockCol,  rockBlend);
    col = mix(col, snow,  snowBlend);

    //Diffuse 

    vec3 norm = normalize(vWorldPos);
    float diffuse = max(dot(norm, lightDir), 0.0);

    //Specular
    float specularStrength = 0.5;

    norm = normalize(vNormal);
    vec3 viewDir = normalize(viewPos - vWorldPos);
    vec3 reflectDir = reflect(lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * vec3(1.0, 1.0, 1.0);  
    float waterMask = step(uOceanLevel, h);
    specular *= waterMask;;
    col *= diffuse;
    //col *= specular;
  

    // ---- Output ----
    FragColor = vec4(vec3(col), 1.0);
    //FragColor = vec4(h,h,h, 1.0);
}

