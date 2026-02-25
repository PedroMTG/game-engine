#include <cmath>

struct Mat4
{
    float data[16];
};

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

const char* vertexShaderSource = R"(
#version 120

attribute vec3 aPos;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 120

uniform vec3 color;

void main()
{
    gl_FragColor = vec4(color, 1.0);
}
)";
Mat4 perspective(float fov, float aspect, float near, float far)
{
    Mat4 m = {};
    float tanHalfFov = tan(fov / 2.0f);

    m.data[0] = 1.0f / (aspect * tanHalfFov);
    m.data[5] = 1.0f / tanHalfFov;
    m.data[10] = -(far + near) / (far - near);
    m.data[11] = -1.0f;
    m.data[14] = -(2.0f * far * near) / (far - near);

    return m;
}
Mat4 translate(float x, float y, float z)
{
    Mat4 m = {};
    m.data[0] = 1;
    m.data[5] = 1;
    m.data[10] = 1;
    m.data[15] = 1;

    m.data[12] = x;
    m.data[13] = y;
    m.data[14] = z;

    return m;
}

float camX = 0.0f;
float camY = 3.0f;
float camZ = 0.0f;

float yaw = -90.0f;
float pitch = 0.0f;

float lastX = 400;
float lastY = 300;
bool firstMouse = true;

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;
}
struct Vec3
{
    float x, y, z;
};


Vec3 normalize(Vec3 v)
{
    float len = sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
    return { v.x/len, v.y/len, v.z/len };
}

Vec3 cross(Vec3 a, Vec3 b)
{
    return {
        a.y*b.z - a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x
    };
}

Vec3 subtract(Vec3 a, Vec3 b)
{
    return { a.x-b.x, a.y-b.y, a.z-b.z };
}
Mat4 lookAt(Vec3 pos, Vec3 target, Vec3 up)
{
    Vec3 forward = normalize(subtract(target, pos));
    Vec3 right = normalize(cross(forward, up));
    Vec3 newUp = cross(right, forward);

    Mat4 m = {};

    m.data[0] = right.x;
    m.data[4] = right.y;
    m.data[8] = right.z;

    m.data[1] = newUp.x;
    m.data[5] = newUp.y;
    m.data[9] = newUp.z;

    m.data[2] = -forward.x;
    m.data[6] = -forward.y;
    m.data[10] = -forward.z;

    m.data[15] = 1.0f;

    m.data[12] = -(right.x*pos.x + right.y*pos.y + right.z*pos.z);
    m.data[13] = -(newUp.x*pos.x + newUp.y*pos.y + newUp.z*pos.z);
    m.data[14] = forward.x*pos.x + forward.y*pos.y + forward.z*pos.z;

    return m;
}

// =========================
// FÍSICA
// =========================
float velocityY = 0.0f;
float gravity = -0.005f;
bool onGround = false;

float playerHeight = 1.8f;

// =========================
// CUBO (plataforma)
// =========================
Vec3 cubePos = {0.0f, 0.0f, 0.0f};
float cubeSize = 1.0f;

struct AABB
{
    Vec3 min;
    Vec3 max;
};
bool checkCollision(AABB a, AABB b)
{
    return (a.max.x > b.min.x && a.min.x < b.max.x) &&
           (a.max.y > b.min.y && a.min.y < b.max.y) &&
           (a.max.z > b.min.z && a.min.z < b.max.z);
}











int main()
{
    
    
    if (!glfwInit())
{
    std::cout << "GLFW init failed\n";
    return -1;
}

glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);


GLFWwindow* window = glfwCreateWindow(800, 600, "Engine", NULL, NULL);
if (!window)
{
    std::cout << "Window creation failed\n";
    glfwTerminate();
    return -1;
}

glfwMakeContextCurrent(window);

if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
{
    std::cout << "Failed to initialize GLAD\n";
    return -1;
}

float vertices[] = {
    // frente
    -0.5f,-0.5f, 0.5f,
     0.5f,-0.5f, 0.5f,
     0.5f, 0.5f, 0.5f,
     0.5f, 0.5f, 0.5f,
    -0.5f, 0.5f, 0.5f,
    -0.5f,-0.5f, 0.5f,

    // trás
    -0.5f,-0.5f,-0.5f,
    -0.5f, 0.5f,-0.5f,
     0.5f, 0.5f,-0.5f,
     0.5f, 0.5f,-0.5f,
     0.5f,-0.5f,-0.5f,
    -0.5f,-0.5f,-0.5f,

    // esquerda
    -0.5f, 0.5f, 0.5f,
    -0.5f, 0.5f,-0.5f,
    -0.5f,-0.5f,-0.5f,
    -0.5f,-0.5f,-0.5f,
    -0.5f,-0.5f, 0.5f,
    -0.5f, 0.5f, 0.5f,

    // direita
     0.5f, 0.5f, 0.5f,
     0.5f,-0.5f,-0.5f,
     0.5f, 0.5f,-0.5f,
     0.5f,-0.5f,-0.5f,
     0.5f, 0.5f, 0.5f,
     0.5f,-0.5f, 0.5f,

    // topo
    -0.5f, 0.5f,-0.5f,
    -0.5f, 0.5f, 0.5f,
     0.5f, 0.5f, 0.5f,
     0.5f, 0.5f, 0.5f,
     0.5f, 0.5f,-0.5f,
    -0.5f, 0.5f,-0.5f,

    // baixo
    -0.5f,-0.5f,-0.5f,
     0.5f,-0.5f, 0.5f,
    -0.5f,-0.5f, 0.5f,
     0.5f,-0.5f, 0.5f,
    -0.5f,-0.5f,-0.5f,
     0.5f,-0.5f,-0.5f
};
float cubeEdges[] = {
    // base
    -0.5f,-0.5f,-0.5f,  0.5f,-0.5f,-0.5f,
     0.5f,-0.5f,-0.5f,  0.5f,-0.5f, 0.5f,
     0.5f,-0.5f, 0.5f, -0.5f,-0.5f, 0.5f,
    -0.5f,-0.5f, 0.5f, -0.5f,-0.5f,-0.5f,

    // topo
    -0.5f, 0.5f,-0.5f,  0.5f, 0.5f,-0.5f,
     0.5f, 0.5f,-0.5f,  0.5f, 0.5f, 0.5f,
     0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.5f,
    -0.5f, 0.5f, 0.5f, -0.5f, 0.5f,-0.5f,

    // ligações verticais
    -0.5f,-0.5f,-0.5f, -0.5f, 0.5f,-0.5f,
     0.5f,-0.5f,-0.5f,  0.5f, 0.5f,-0.5f,
     0.5f,-0.5f, 0.5f,  0.5f, 0.5f, 0.5f,
    -0.5f,-0.5f, 0.5f, -0.5f, 0.5f, 0.5f
};
glEnable(GL_DEPTH_TEST);
glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
glfwSetCursorPosCallback(window, mouse_callback);

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    unsigned int edgeVAO, edgeVBO;
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);



    glGenVertexArrays(1, &edgeVAO);
    glGenBuffers(1, &edgeVBO);

    glBindVertexArray(edgeVAO);
    
    glBindBuffer(GL_ARRAY_BUFFER, edgeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeEdges), cubeEdges, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

 

    int projLoc = glGetUniformLocation(shaderProgram, "projection");
    int viewLoc = glGetUniformLocation(shaderProgram, "view");
    int modelLoc = glGetUniformLocation(shaderProgram, "model");
    int colorLoc = glGetUniformLocation(shaderProgram, "color");
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);



glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

float deltaTime = 0.0f;
float lastFrame = 0.0f;

while (!glfwWindowShouldClose(window))
{
    
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // =========================
    // CALCULAR DIREÇÃO
    // =========================
    float radYaw = yaw * 3.1415f / 180.0f;
    float radPitch = pitch * 3.1415f / 180.0f;

    Vec3 front = {
        cos(radYaw) * cos(radPitch),
        sin(radPitch),
        sin(radYaw) * cos(radPitch)
    };

    front = normalize(front);

    Vec3 right = normalize(cross(front, {0.0f, 1.0f, 0.0f}));

    float speed = 5.0f * deltaTime;

    // =========================
    // MOVIMENTO (horizontal apenas)
    // =========================
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        camX += front.x * speed;
        camZ += front.z * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        camX -= front.x * speed;
        camZ -= front.z * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        camX -= right.x * speed;
        camZ -= right.z * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        camX += right.x * speed;
        camZ += right.z * speed;
    }

    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && onGround)
    {
        velocityY = 5.0f;
        onGround = false;
    }

    // =========================
    // GRAVIDADE
    // =========================
    float gravity = -9.8f;
    velocityY += gravity * deltaTime;
    camY += velocityY * deltaTime;

    onGround = false;

    // =========================
    // COLISÃO COM TODOS OS CUBOS
    // =========================
    int playerBlockX = (int)floor(camX);
    int playerBlockZ = (int)floor(camZ);

    int collisionDistance = 2;

    float half = cubeSize / 2.0f;
    float playerFeet = camY - playerHeight;

    for (int x = -collisionDistance; x <= collisionDistance; x++)
    {
        for (int z = -collisionDistance; z <= collisionDistance; z++)
        {
            int worldX = playerBlockX + x;
            int worldZ = playerBlockZ + z;

            float cubeTop = 0.0f + half;

            float cubeMinX = worldX - half;
            float cubeMaxX = worldX + half;
            float cubeMinZ = worldZ - half;
            float cubeMaxZ = worldZ + half;

            if (camX > cubeMinX && camX < cubeMaxX &&
                camZ > cubeMinZ && camZ < cubeMaxZ)
            {
                if (velocityY <= 0.0f && playerFeet <= cubeTop)
                {
                    camY = cubeTop + playerHeight;
                    velocityY = 0.0f;
                    onGround = true;
                }
            }
        }
    }

    // =========================
    // MATRIZES
    // =========================
    float aspect = 800.0f / 600.0f;
    Mat4 proj = perspective(3.1415f / 4.0f, aspect, 0.1f, 100.0f);

    Vec3 cameraTarget = {
        camX + front.x,
        camY + front.y,
        camZ + front.z
    };

    Mat4 view = lookAt(
        {camX, camY, camZ},
        cameraTarget,
        {0.0f, 1.0f, 0.0f}
    );

    // =========================
    // RENDERIZAÇÃO
    // =========================
    glUseProgram(shaderProgram);
    glUniformMatrix4fv(projLoc, 1, GL_FALSE, proj.data);
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, view.data);

    glBindVertexArray(VAO); // VAO do cubo sólido
    glUniform3f(colorLoc, 1.0f, 0.5f, 0.2f);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glBindVertexArray(edgeVAO); // VAO das linhas
    glUniform3f(colorLoc, 0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glDrawArrays(GL_LINES, 0, 24);

    int renderDistance = 15;

    for (int x = -renderDistance; x <= renderDistance; x++)
    {
    for (int z = -renderDistance; z <= renderDistance; z++)
    {
        int worldX = playerBlockX + x;
        int worldZ = playerBlockZ + z;

        Mat4 model = translate(worldX, 0.0f, worldZ);
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, model.data);

        // 🔶 Cubo sólido
        glBindVertexArray(VAO);
        glUniform3f(colorLoc, 1.0f, 0.5f, 0.2f);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // ⚫ Bordas
        glBindVertexArray(edgeVAO);
        glUniform3f(colorLoc, 0.0f, 0.0f, 0.0f);
        glLineWidth(2.0f);
        glDrawArrays(GL_LINES, 0, 24);
    }
    }

    glfwSwapBuffers(window);
    glfwPollEvents();
}

    glfwTerminate();
    return 0;
}