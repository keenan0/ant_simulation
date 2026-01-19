#version 330 core

in vec3 ex_Color;
in vec3 frag_Position;
in vec3 frag_Normal;

struct ProprMaterial
{
    vec3 emission;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininessValue;
};

struct Light
{
    vec4 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    vec3 attenuation;
};

uniform ProprMaterial materialShader;
uniform Light lightShader;
uniform vec3 obsShader;

uniform int codCol;

out vec3 out_Color;

float hash(vec2 p) {
    p = 50.0 * fract(p * 0.3183099 + vec2(0.71, 0.113));
    return -1.0 + 2.0 * fract(p.x * p.y * (p.x + p.y));
}

float noise(vec2 p) {
    vec2 i = floor(p);
    vec2 f = fract(p);
    vec2 u = f * f * (3.0 - 2.0 * f); 
    
    return mix(mix(hash(i + vec2(0.0, 0.0)), hash(i + vec2(1.0, 0.0)), u.x),
               mix(hash(i + vec2(0.0, 1.0)), hash(i + vec2(1.0, 1.0)), u.x), u.y);
}

float GetSurfaceHeight(vec2 pos) {
    float h = 0.0;
    float amplitude = 0.5;
    float frequency = 1.0;

    for (int i = 0; i < 4; i++) {
        h += amplitude * noise(pos * frequency);
        frequency *= 2.0;
        amplitude *= 0.5;
    }
    
    return h;
}

void main(void)
{
    vec3 grassColor; 
    if (codCol == 1) 
    {
        // Cazul pentru obiecte complet negre (triunghiurile/punctele)
        out_Color = vec3(0.0, 0.0, 0.0);
    } 
    else 
    {
        vec3 N;
        vec3 surfaceBaseColor = ex_Color;

        if (codCol == 2) 
        {
            float bumpStrength = 0.15;
            float epsilon = 0.05;

            float hCenter = GetSurfaceHeight(frag_Position.xy);
            float hRight  = GetSurfaceHeight(frag_Position.xy + vec2(epsilon, 0.0));
            float hUp     = GetSurfaceHeight(frag_Position.xy + vec2(0.0, epsilon));

            float dHdX = (hRight - hCenter) / epsilon;
            float dHdY = (hUp - hCenter) / epsilon;
            
	    vec3 bump = vec3(dHdX, dHdY, 0.0) * bumpStrength;
	    
	    N = normalize(frag_Normal - bump);

	    if (dot(N, frag_Normal) < 0.0) {
  	        N = frag_Normal; 
	    }
        } else if (codCol == 3) {
            vec3 grassGreen = vec3(0.1, 0.4, 0.0);
            float noiseVal = noise(frag_Position.xy * 10.0);
            surfaceBaseColor = grassGreen + noiseVal * 0.015;
            
            N = normalize(frag_Normal);
        } else {
            N = normalize(frag_Normal);
        }

        vec3 positionVertex3D = frag_Position;
        vec3 positionSource3D = vec3(lightShader.position);
        float distSV = distance(positionSource3D, positionVertex3D);

        vec3 lightDir;
        if (lightShader.position.w == 0.0)
            lightDir = normalize(positionSource3D);
        else
            lightDir = normalize(positionSource3D - positionVertex3D);

        // Iluminare Diffuse
        float diffCoeff = max(dot(N, lightDir), 0.0);
        vec3 diffuse_term = diffCoeff * lightShader.diffuse * materialShader.diffuse;

        // Iluminare Specular
        vec3 viewDir = normalize(obsShader - positionVertex3D);
        vec3 reflectDir = normalize(reflect(-lightDir, N));
        float specCoeff = pow(max(dot(viewDir, reflectDir), 0.0), materialShader.shininessValue);
        vec3 specular_term = specCoeff * lightShader.specular * materialShader.specular;

        // Restul calculelor (Ambient, Atenuare, Emission)
        vec3 emission = materialShader.emission;
        vec3 ambient_model = vec3(0.2, 0.2, 0.2) * materialShader.ambient;
        vec3 ambient_term = lightShader.ambient * materialShader.ambient;

        float attenuation_factor = 1.0;
        if (lightShader.position.w != 0.0)
            attenuation_factor = 1.0 / (lightShader.attenuation[0] + lightShader.attenuation[1]*distSV + lightShader.attenuation[2]*distSV*distSV);

        vec3 ambient_total = ambient_model + attenuation_factor * ambient_term;
        vec3 diffuse_total = attenuation_factor * diffuse_term;
        vec3 specular_total = attenuation_factor * specular_term;

	if (codCol == 3) {
   		specular_total = vec3(0.0);
	}

        vec3 finalColor = (ambient_total + diffuse_total) * surfaceBaseColor + specular_total + materialShader.emission;

        out_Color = clamp(finalColor, 0.0, 1.0);
    }
}