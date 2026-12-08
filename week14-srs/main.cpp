// 14-апта СӨЖ: «Материалдар стенді»
//
// Бір сахна - екі қатар куб:
//   1-қатар (МАТЕРИАЛ):  A B C D E,  x = -4 -2 0 2 4,  shininess 4/16/32/128/256, specular 0.1/0.3/0.6/0.9/1.0
//   2-қатар (ҚАШЫҚТЫҚ): 1..5, z = -2 -6 -10 -16 -24, материал бірдей (C кубы)
// Жарық көзі (кішкентай ақ куб) 1-қатардың бойымен жүреді.
//
// Басқару:  W A S D + тінтуір (камера) · Esc
//   B  Фонг <-> Блинн-Фонг            M  жылтырлық картасы қосу/өшіру
//   N  әлсіреу қосу/өшіру             P  нүктелік жарық <-> прожектор
//   [ ]  бүкіл стендтің shininess-ін масштабтау (x0.5 ... x4)
// Күй терезе тақырыбында жазылып тұрады.
//
// Тексеру флагтары (скриншоттар үшін):
//   --phong --nomap --noatt --spot --scale f --light-x f --time t
//   --cam x,y,z --yaw a --pitch a --fov a --shot f.ppm
//   --record папка --frames N --fps F --spot-from K   (бейнеге кадрлар жазу)
//   --table   (қолмен есептеулермен салыстыру үшін сандарды консольге шығару, терезесіз)
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

#ifndef ASSET_DIR
#define ASSET_DIR "assets"
#endif

// позиция(3) + UV(2) + нормаль(3), stride = 8; барлық 10 куб бір VAO-мен сызылады
float vertices[] = {
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   0.0f, 0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,   0.0f, 0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   0.0f, 0.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   0.0f, 0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   0.0f, 0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,   0.0f, 0.0f, 1.0f,

     0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   0.0f, 0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,  1.0f, 0.0f,   0.0f, 0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   0.0f, 0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   0.0f, 0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   0.0f, 0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f,   0.0f, 0.0f, -1.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,  -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  1.0f, 0.0f,  -1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,  -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,  -1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,  -1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  -1.0f, 0.0f, 0.0f,

     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   1.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 1.0f,   1.0f, 0.0f, 0.0f,

    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,   0.0f, 1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,   0.0f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   0.0f, 1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,   0.0f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   0.0f, 1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,   0.0f, 1.0f, 0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   0.0f, -1.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,   0.0f, -1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 1.0f,   0.0f, -1.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   0.0f, -1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 1.0f,   0.0f, -1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 1.0f,   0.0f, -1.0f, 0.0f,
};

// ---- Материал пресеттері (1-қатар) ----
struct MatPreset { float shininess; glm::vec3 spec; const char* name; };
MatPreset row1[5] = {
    {  4.0f, glm::vec3(0.1f), "rubber"  },
    { 16.0f, glm::vec3(0.3f), "wood"    },
    { 32.0f, glm::vec3(0.6f), "plastic" },
    {128.0f, glm::vec3(0.9f), "metal"   },
    {256.0f, glm::vec3(1.0f), "chrome"  },
};
const float row1X[5] = {-4.0f, -2.0f, 0.0f, 2.0f, 4.0f};
const float row1Y = 1.2f;
// 2-қатар: z = -2, -6, -10, -16, -24 (диаграммадағыдай x = -4 ... 4: куб бір-бірін жаппайды)
const float row2Z[5] = {-2.0f, -6.0f, -10.0f, -16.0f, -24.0f};
const float row2X[5] = {-4.0f, -2.0f, 0.0f, 2.0f, 4.0f};
const float row2Y = -2.5f;

// ---- Камера ----
glm::vec3 camPos = glm::vec3(0.0f, 1.0f, 8.0f), camFront = glm::vec3(0.0f, 0.0f, -1.0f), camUp = glm::vec3(0, 1, 0);
float yaw = -90.0f, pitch = -8.0f, fov = 50.0f, lastX = 400.0f, lastY = 300.0f;
bool firstMouse = true;
const int gWidth = 800, gHeight = 600;

// ---- Күй (терезе тақырыбында көрсетіледі) ----
bool useBlinn = true;      // B
bool useSpecMap = true;    // M
bool useAtt = true;        // N
bool spotMode = false;     // P
float shinScale = 1.0f;    // [ ]  x0.5 ... x4
float lightXFlag = 0.0f; bool lightXGiven = false;
float simTime = -1.0f;
const float Kc = 1.0f, Kl = 0.09f, Kq = 0.032f;

// әлсіреу формуласы: бағдарлама мен --table бір функцияны қолданады
float attenuation(float d) { return 1.0f / (Kc + Kl * d + Kq * d * d); }

void updateFront() {
    glm::vec3 d;
    d.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    d.y = sin(glm::radians(pitch));
    d.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    camFront = glm::normalize(d);
}
void mouse_callback(GLFWwindow*, double xpos, double ypos) {
    if (firstMouse) { lastX = (float)xpos; lastY = (float)ypos; firstMouse = false; }
    yaw += ((float)xpos - lastX) * 0.1f;
    pitch += (lastY - (float)ypos) * 0.1f;
    lastX = (float)xpos; lastY = (float)ypos;
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
    updateFront();
}

void processInput(GLFWwindow* w, float dt) {
    if (glfwGetKey(w, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(w, true);
    float speed = 4.0f * dt;
    glm::vec3 right = glm::normalize(glm::cross(camFront, camUp));
    if (glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS) camPos += speed * camFront;
    if (glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS) camPos -= speed * camFront;
    if (glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS) camPos -= right * speed;
    if (glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS) camPos += right * speed;

    // [ ] - бүкіл стендтің shininess-ін ОРТАҚ коэффициентке көбейту (қатардағы айырмашылық сақталады)
    if (glfwGetKey(w, GLFW_KEY_RIGHT_BRACKET) == GLFW_PRESS) shinScale = std::min(4.0f, shinScale * (1.0f + 1.0f * dt));
    if (glfwGetKey(w, GLFW_KEY_LEFT_BRACKET) == GLFW_PRESS) shinScale = std::max(0.5f, shinScale / (1.0f + 1.0f * dt));

    static bool prev[512] = {};
    auto hit = [&](int key) { bool n = glfwGetKey(w, key) == GLFW_PRESS; bool h = n && !prev[key]; prev[key] = n; return h; };
    if (hit(GLFW_KEY_B)) useBlinn = !useBlinn;
    if (hit(GLFW_KEY_M)) useSpecMap = !useSpecMap;
    if (hit(GLFW_KEY_N)) useAtt = !useAtt;
    if (hit(GLFW_KEY_P)) spotMode = !spotMode;
}

// ---------- шейдерлер ----------
const char* vsMain = R"(#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec3 aNormal;
out vec3 FragPos;
out vec3 Normal;
out vec2 vTexCoord;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix;
void main() {
    FragPos   = vec3(model * vec4(aPos, 1.0));
    Normal    = normalMatrix * aNormal;
    vTexCoord = aTexCoord;
    gl_Position = projection * view * vec4(FragPos, 1.0);
})";

// struct-тар uniform-нан БҰРЫН жарияланған
const char* fsMain = R"(#version 330 core
struct Material {
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
    float shininess;
};
struct Light {
    vec3  position;
    vec3  direction;       // прожектор осі (жарықтан сахна ортасына)
    vec3  ambient;
    vec3  diffuse;
    vec3  specular;
    float Kc, Kl, Kq;
    float cutOff;          // cos(12.5 градус)
    float outerCutOff;     // cos(17.5 градус)
};

in vec3 FragPos;
in vec3 Normal;
in vec2 vTexCoord;
out vec4 FragColor;

uniform sampler2D diffuseMap;     // 0-бірлік
uniform sampler2D specularMap;    // 1-бірлік
uniform vec3 viewPos;             // әр кадр жаңарады
uniform Material material;
uniform Light light;
uniform bool useBlinn;            // B
uniform bool useSpecMap;          // M
uniform bool useAtt;              // N
uniform bool spotMode;            // P

void main() {
    vec3 norm     = normalize(Normal);
    vec3 lightDir = normalize(light.position - FragPos);
    vec3 viewDir  = normalize(viewPos - FragPos);
    vec3 tex      = texture(diffuseMap, vTexCoord).rgb;

    vec3 ambient = light.ambient * material.ambient * tex;

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = light.diffuse * (diff * material.diffuse) * tex;

    float spec;
    if (useBlinn) {
        vec3 halfway = normalize(lightDir + viewDir);        // ҚОСУ, минус емес
        spec = pow(max(dot(norm, halfway), 0.0), material.shininess);
    } else {
        vec3 reflectDir = reflect(-lightDir, norm);
        spec = pow(max(dot(reflectDir, viewDir), 0.0), material.shininess);
    }
    vec3 specMap = useSpecMap ? texture(specularMap, vTexCoord).rgb : vec3(1.0);   // M: карта if арқылы қосылады
    vec3 specular = light.specular * (spec * material.specular * specMap);

    // P: прожектор. clamp арқылы жұмсақ шет; intensity ambient-ке ҚОЛДАНЫЛМАЙДЫ
    if (spotMode) {
        float theta     = dot(lightDir, normalize(-light.direction));
        float epsilon   = light.cutOff - light.outerCutOff;
        float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
        diffuse  *= intensity;
        specular *= intensity;
    }

    // N: әлсіреу ҮШ құраушыға да (ambient те)
    float att = 1.0;
    if (useAtt) {
        float d = length(light.position - FragPos);
        att = 1.0 / (light.Kc + light.Kl * d + light.Kq * d * d);
    }
    ambient  *= att;
    diffuse  *= att;
    specular *= att;

    FragColor = vec4(ambient + diffuse + specular, 1.0);
})";

// жарық көзі: бөлек қарапайым шейдер (шам жарықтанбайды, таза ақ)
const char* vsLamp = R"(#version 330 core
layout (location = 0) in vec3 aPos;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main() { gl_Position = projection * view * model * vec4(aPos, 1.0); })";
const char* fsLamp = R"(#version 330 core
out vec4 FragColor;
void main() { FragColor = vec4(1.0); })";

GLuint compile(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[1024]; glGetShaderInfoLog(s, 1024, nullptr, log); std::fprintf(stderr, "Shader error: %s\n", log); }
    return s;
}
GLuint makeProgram(const char* vs, const char* fs) {
    GLuint v = compile(GL_VERTEX_SHADER, vs), f = compile(GL_FRAGMENT_SHADER, fs);
    GLuint p = glCreateProgram();
    glAttachShader(p, v); glAttachShader(p, f);
    glLinkProgram(p);
    GLint ok;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) { char log[1024]; glGetProgramInfoLog(p, 1024, nullptr, log); std::fprintf(stderr, "Link error: %s\n", log); }
    glDeleteShader(v); glDeleteShader(f);
    return p;
}

unsigned int loadTexture(const char* path) {
    unsigned int id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    stbi_set_flip_vertically_on_load(true);
    int w, h, n;
    unsigned char* data = stbi_load(path, &w, &h, &n, 0);
    if (data) {
        GLenum fmt = (n == 4) ? GL_RGBA : (n == 1 ? GL_RED : GL_RGB);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, fmt, w, h, 0, fmt, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        std::cout << path << "  " << w << "x" << h << "  арна: " << n << std::endl;
    } else {
        std::cerr << "Сурет жүктелмеді: " << path << std::endl;
    }
    stbi_image_free(data);
    return id;
}

void saveShot(const char* path, int w, int h) {
    std::vector<unsigned char> px(w * h * 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, px.data());
    FILE* f = std::fopen(path, "wb");
    if (!f) return;
    std::fprintf(f, "P6\n%d %d\n255\n", w, h);
    for (int y = h - 1; y >= 0; y--) std::fwrite(&px[y * w * 3], 1, w * 3, f);
    std::fclose(f);
}

// ---- --table: қолмен есептеулермен салыстыру ----
void printTable() {
    std::printf("== 1-есеп: spec = 0.9^n (cos = 0.9)\n");
    for (float n : {4.f, 16.f, 32.f, 128.f, 256.f}) std::printf("n = %5.0f   0.9^n = %.10f\n", n, std::pow(0.9f, n));
    std::printf("\n== 2-есеп: att = 1/(Kc + Kl d + Kq d^2),  Kc=%.2f Kl=%.2f Kq=%.3f\n", Kc, Kl, Kq);
    float a2 = attenuation(2.0f);
    for (float d : {2.f, 6.f, 10.f, 16.f, 24.f})
        std::printf("d = %4.0f   denom = %8.4f   att = %.6f\n", d, Kc + Kl * d + Kq * d * d, attenuation(d));
    std::printf("att(2)/att(24) = %.3f  (соңғы куб осынша есе әлсіз)\n", a2 / attenuation(24.0f));

    std::printf("\n== 3-есеп: N=(0,1,0) L=(-0.707,0.707,0) V=(0.966,0.259,0)\n");
    glm::vec3 N(0, 1, 0), L(-0.707f, 0.707f, 0), V(0.966f, 0.259f, 0);
    glm::vec3 R = glm::reflect(-L, N);
    glm::vec3 H = glm::normalize(L + V);
    float rv = glm::dot(R, V), nh = glm::dot(N, H);
    std::printf("R = (%.3f, %.3f, %.3f)\n", R.x, R.y, R.z);
    std::printf("H = (%.4f, %.4f, %.4f)  |L+V| = %.4f\n", H.x, H.y, H.z, glm::length(L + V));
    std::printf("R.V = %.4f  угол = %.2f deg\n", rv, glm::degrees(std::acos(rv)));
    std::printf("N.H = %.4f  угол = %.2f deg\n", nh, glm::degrees(std::acos(nh)));
    std::printf("shin 32:  Phong spec = %.6f   Blinn spec = %.6f\n", std::pow(std::max(rv, 0.f), 32.f), std::pow(std::max(nh, 0.f), 32.f));
    std::printf("Blinn 4x = 128: spec = %.6f\n", std::pow(std::max(nh, 0.f), 128.f));

    std::printf("\n== 5-есеп: cutOff = cos(12.5), outerCutOff = cos(17.5)\n");
    float cut = std::cos(glm::radians(12.5f)), outer = std::cos(glm::radians(17.5f));
    float eps = cut - outer;
    std::printf("cutOff = %.5f  outerCutOff = %.5f  epsilon = %.5f\n", cut, outer, eps);
    for (float deg : {10.f, 15.f, 20.f}) {
        float c = std::cos(glm::radians(deg));
        float inten = std::min(1.f, std::max(0.f, (c - outer) / eps));
        std::printf("%4.0f deg  cos = %.5f   intensity = %.4f\n", deg, c, inten);
    }
}

int main(int argc, char** argv) {
    const char* shotPath = nullptr;
    const char* recordDir = nullptr;
    int recFrames = 0, recFps = 15, spotFrom = 1 << 30;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : ""; };
        if (a == "--table") { printTable(); return 0; }
        else if (a == "--shot") shotPath = argv[++i];
        else if (a == "--record") recordDir = argv[++i];
        else if (a == "--frames") recFrames = std::atoi(next().c_str());
        else if (a == "--fps") recFps = std::atoi(next().c_str());
        else if (a == "--spot-from") spotFrom = std::atoi(next().c_str());
        else if (a == "--phong") useBlinn = false;
        else if (a == "--nomap") useSpecMap = false;
        else if (a == "--noatt") useAtt = false;
        else if (a == "--spot") spotMode = true;
        else if (a == "--scale") shinScale = (float)std::atof(next().c_str());
        else if (a == "--light-x") { lightXFlag = (float)std::atof(next().c_str()); lightXGiven = true; }
        else if (a == "--time") simTime = (float)std::atof(next().c_str());
        else if (a == "--fov") fov = (float)std::atof(next().c_str());
        else if (a == "--yaw") yaw = (float)std::atof(next().c_str());
        else if (a == "--pitch") pitch = (float)std::atof(next().c_str());
        else if (a == "--cam") std::sscanf(next().c_str(), "%f,%f,%f", &camPos.x, &camPos.y, &camPos.z);
    }

    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
    GLFWwindow* window = glfwCreateWindow(gWidth, gHeight, "Week 14 SRS - Material stand", nullptr, nullptr);
    if (!window) { std::fprintf(stderr, "Window error\n"); glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) { std::fprintf(stderr, "GLEW error\n"); return -1; }
    glGetError();

    bool offline = shotPath || recordDir;
    if (!offline) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        glfwSetCursorPosCallback(window, mouse_callback);
    }
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    GLuint shader = makeProgram(vsMain, fsMain);
    GLuint lamp   = makeProgram(vsLamp, fsLamp);

    GLuint vao, vbo;                       // ЖАЛҒЫЗ VAO - барлық кубқа ортақ
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(2);

    unsigned int diffuseTex  = loadTexture((std::string(ASSET_DIR) + "/container.png").c_str());
    unsigned int specularTex = loadTexture((std::string(ASSET_DIR) + "/container_specular.png").c_str());
    glUseProgram(shader);
    glUniform1i(glGetUniformLocation(shader, "diffuseMap"), 0);
    glUniform1i(glGetUniformLocation(shader, "specularMap"), 1);   // екінші бірлік
    updateFront();

    std::string lastTitle;
    float lastTime = (float)glfwGetTime();
    int frame = 0;
    const glm::vec3 sceneCenter(0.0f, -0.5f, -8.0f);     // прожектор осі осы нүктеге қарайды
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        float now = (float)glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;
        float t = simTime >= 0.0f ? simTime : now;
        if (recordDir) { t = (float)frame / (float)recFps; spotMode = frame >= spotFrom; }
        if (!offline) processInput(window, dt);

        // жарық көзі 1-қатардың үстінде x осі бойымен жүреді: -4 ... +4 (period 20 с)
        float lx = lightXGiven ? lightXFlag : 4.0f * std::sin(t * 2.0f * 3.14159265f / 20.0f);
        glm::vec3 lightPos(lx, 1.6f, 1.8f);
        glm::vec3 spotDir = glm::normalize(sceneCenter - lightPos);   // жарық қозғалғанда әр кадр жаңарады

        glClearColor(0.04f, 0.04f, 0.06f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(fov), (float)gWidth / gHeight, 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(camPos, camPos + camFront, camUp);

        glUseProgram(shader);                                           // uniform-дар glUseProgram-нан кейін
        auto loc = [&](const char* n) { return glGetUniformLocation(shader, n); };
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, diffuseTex);
        glActiveTexture(GL_TEXTURE1);                                   // glActiveTexture әрқашан glBindTexture-тан бұрын
        glBindTexture(GL_TEXTURE_2D, specularTex);

        glUniformMatrix4fv(loc("projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(loc("view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniform3fv(loc("viewPos"), 1, glm::value_ptr(camPos));        // render циклінде

        glUniform3fv(loc("light.position"), 1, glm::value_ptr(lightPos));
        glUniform3fv(loc("light.direction"), 1, glm::value_ptr(spotDir));
        glUniform3f(loc("light.ambient"), 0.2f, 0.2f, 0.2f);
        glUniform3f(loc("light.diffuse"), 0.8f, 0.8f, 0.8f);
        glUniform3f(loc("light.specular"), 1.0f, 1.0f, 1.0f);
        glUniform1f(loc("light.Kc"), Kc);
        glUniform1f(loc("light.Kl"), Kl);
        glUniform1f(loc("light.Kq"), Kq);
        glUniform1f(loc("light.cutOff"), glm::cos(glm::radians(12.5f)));
        glUniform1f(loc("light.outerCutOff"), glm::cos(glm::radians(17.5f)));
        glUniform1i(loc("useBlinn"), useBlinn ? 1 : 0);
        glUniform1i(loc("useSpecMap"), useSpecMap ? 1 : 0);
        glUniform1i(loc("useAtt"), useAtt ? 1 : 0);
        glUniform1i(loc("spotMode"), spotMode ? 1 : 0);
        int locModel = loc("model"), locNormal = loc("normalMatrix");

        auto drawCube = [&](glm::vec3 pos, const MatPreset& m) {
            // материал uniform-дары ӘР КУБ үшін циклде жаңартылады (әйтпесе бесеуі бірдей көрінеді)
            glUniform3f(loc("material.ambient"), 1.0f, 1.0f, 1.0f);
            glUniform3f(loc("material.diffuse"), 1.0f, 1.0f, 1.0f);
            glUniform3fv(loc("material.specular"), 1, glm::value_ptr(m.spec));
            glUniform1f(loc("material.shininess"), m.shininess * shinScale);
            glm::mat4 model = glm::translate(glm::mat4(1.0f), pos);
            glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(model)));
            glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(model));
            glUniformMatrix3fv(locNormal, 1, GL_FALSE, glm::value_ptr(normalMatrix));
            glDrawArrays(GL_TRIANGLES, 0, 36);
        };

        glBindVertexArray(vao);
        for (int i = 0; i < 5; i++) drawCube(glm::vec3(row1X[i], row1Y, 0.0f), row1[i]);           // 1-қатар: материал
        for (int i = 0; i < 5; i++) drawCube(glm::vec3(row2X[i], row2Y, row2Z[i]), row1[2]);       // 2-қатар: C материалы, қашықтық

        // шам: бөлек шейдер, сол VAO
        glUseProgram(lamp);
        glUniformMatrix4fv(glGetUniformLocation(lamp, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(lamp, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glm::mat4 lampModel = glm::translate(glm::mat4(1.0f), lightPos);
        lampModel = glm::scale(lampModel, glm::vec3(0.25f));
        glUniformMatrix4fv(glGetUniformLocation(lamp, "model"), 1, GL_FALSE, glm::value_ptr(lampModel));
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // терезе тақырыбы: төрт ауыстырғыштың күйі
        char title[220];
        std::snprintf(title, sizeof(title), "Stand | B: %s | M: specMap %s | N: attenuation %s | P: %s | shininess x%.2f",
                      useBlinn ? "Blinn-Phong" : "Phong", useSpecMap ? "ON" : "OFF", useAtt ? "ON" : "OFF",
                      spotMode ? "SPOTLIGHT" : "point light", shinScale);
        if (lastTitle != title) { glfwSetWindowTitle(window, title); lastTitle = title; }

        frame++;
        if (shotPath && frame == 10) { saveShot(shotPath, gWidth, gHeight); break; }
        if (recordDir) {
            char fn[512];
            std::snprintf(fn, sizeof(fn), "%s/f_%04d.ppm", recordDir, frame - 1);
            saveShot(fn, gWidth, gHeight);
            if (frame >= recFrames) break;
        }
        glfwSwapBuffers(window);
    }
    glfwTerminate();
    return 0;
}
