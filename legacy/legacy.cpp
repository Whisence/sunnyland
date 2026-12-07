#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cstdlib>
#include <cmath>


#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define MAX_OBJECTS 100

#include <vector>

struct Vertex {
    glm::vec2 pos; //Позиция
    glm::vec3 col; //Цвет
    glm::vec2 tex; //текстурные координаты (u, v)
};


const double PI = 3.14159265358979323846; //фиг знает пригодится или нет, пусть будет здесь


static const char* vertex_shader_text =
R"(#version 330 core
uniform mat4 MVP;
in vec2 vPos;
in vec4 vCol;
out vec4 color;
in vec2 vTexCoord; //новый атрибут
out vec2 TexCoord;  // Передаем во фрагментный

void main() {
    gl_Position = MVP * vec4(vPos, 0.0, 1.0);
    color = vCol;
    TexCoord = vTexCoord;  // Просто передаем дальше
    
})";

// Фрагментный шейдер
static const char* fragment_shader_text =
R"(#version 330 core
in vec4 color;
in vec2 TexCoord;
out vec4 FragColor;

uniform sampler2D ourTexture;  // Сэмплер текстуры

void main() {
    //FragColor = vec4(color, 1.0);
    //FragColor = texture(ourTexture, TexCoord) * vec4(color, 1.0);
    FragColor = texture(ourTexture, TexCoord) * vec4(color);
})";


// Обработчик ошибок GLFW
static void error_callback(int error, const char* description) {
    std::cerr << "Error: " << description << std::endl;
}

// Обработчик клавиатуры
static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
}


    float playerX = 0.0f;
    float playerY = 0.0f;
    char playerDir = 'F';//front
    float playerSize = 0.6f;




// Проверка компиляции шейдера
void check_shader_compile(GLuint shader) {
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cerr << "Shader compilation failed:\n" << infoLog << std::endl;
    }
}

GLuint loadTexture(const char* path) {
    GLuint textureID;
    glGenTextures(1, &textureID);
    
    int width, height, nrChannels;

    // Загружаем изображение
    unsigned char* data = stbi_load(path, &width, &height, &nrChannels, 0);
    
    if (data) {
        GLenum format;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4)
            format = GL_RGBA;
        
        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, 
                     format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        
        // Настройки текстуры
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        std::cout << "Texture: " << path 
          << " - channels: " << nrChannels 
          << " (1=GRAY, 3=RGB, 4=RGBA)" << std::endl;

        
        stbi_image_free(data);  // Очищаем данные
        //std::cout << "Successful texture load! " << path << std::endl;
    } else {
        std::cout << "Failed to load texture: " << path << std::endl;
    }
    
    return textureID;
}

const int frameCount = 24;
GLuint allTextures[frameCount];
GLuint playerTexture = 0;
int currentFrame = 0;

void loadAllTextures() {
    const char* animationList[frameCount] = {
        "../src/textures/front/idle_front1.png",
        "../src/textures/front/idle_front2.png",
        "../src/textures/front/idle_front3.png",
        "../src/textures/front/idle_front4.png",
        "../src/textures/front/idle_front5.png",
        "../src/textures/front/idle_front6.png",
        "../src/textures/back/idle_back1.png",
        "../src/textures/back/idle_back2.png",
        "../src/textures/back/idle_back3.png",
        "../src/textures/back/idle_back4.png",
        "../src/textures/back/idle_back5.png",
        "../src/textures/back/idle_back6.png",
        "../src/textures/left/idle_left1.png",
        "../src/textures/left/idle_left2.png",
        "../src/textures/left/idle_left3.png",
        "../src/textures/left/idle_left4.png",
        "../src/textures/left/idle_left5.png",
        "../src/textures/left/idle_left6.png",
        "../src/textures/right/idle_right1.png",
        "../src/textures/right/idle_right2.png",
        "../src/textures/right/idle_right3.png",
        "../src/textures/right/idle_right4.png",
        "../src/textures/right/idle_right5.png",
        "../src/textures/right/idle_right6.png"
    
    };
    for (int i = 0; i < 24; i++) {
        allTextures[i] = loadTexture(animationList[i]);
        if (allTextures[i] == 0) {
            std::cout << "Failed to load: " << animationList[i] << std::endl;
        }
    }

    playerTexture = allTextures[0];
}

int timer = 0;

int frame = 0;

struct GameState {
    glm::vec2 positions[MAX_OBJECTS];
    glm::vec2 sizes[MAX_OBJECTS];
    float objType[MAX_OBJECTS];
    glm::vec2 vel[MAX_OBJECTS];
    //int dir[MAX_OBJECTS];

    GLuint VAOs[MAX_OBJECTS];
    GLuint VBOs[MAX_OBJECTS];
    GLuint textures[MAX_OBJECTS];

    int objectCount;
    int nextObjectID;
};

struct GameState game;

struct Ballsystem{
    int dir[MAX_OBJECTS];

};

struct Ballsystem bls;

void updateObjectVertices(int objID) {
    float x = game.positions[objID].x;
    float y = game.positions[objID].y;
    float sizex = game.sizes[objID].x;
    float sizey = game.sizes[objID].y;

    Vertex vertices[4];

    vertices[0] = {{x - sizex, y + sizey}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f}};
    vertices[1] = {{x + sizex, y + sizey}, {1.0f, 1.0f, 1.0f}, {1.0f, 1.0f}};
    vertices[2] = {{x + sizex, y - sizey}, {1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}};
    vertices[3] = {{x - sizex, y - sizey}, {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}};

    glBindBuffer(GL_ARRAY_BUFFER, game.VBOs[objID]);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
}

void createObjectGraphics( int objID, const char* texturePath) {
    glGenVertexArrays(1, &game.VAOs[objID]);
    glGenBuffers(1, &game.VBOs[objID]);


    //if (game.objType[objID] != 2)
    game.textures[objID] = loadTexture(texturePath);

    glBindVertexArray(game.VAOs[objID]);
    glBindBuffer(GL_ARRAY_BUFFER, game.VBOs[objID]);

    glBufferData(GL_ARRAY_BUFFER, 4 * sizeof(Vertex), NULL, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, col));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex));

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);

    updateObjectVertices(objID);

}

int playerID;
int createObject(float x, float y, float sizex, float sizey, float objType, const char* texturePath){
    int id = game.objectCount;

    if (id >=MAX_OBJECTS) {
        std::cout << "Превышен лимит объектов!" << std::endl;
        return -1;
    }

    game.positions[id] = glm::vec2(x, y);
    game.sizes[id] = glm::vec2(sizex, sizey);
    game.objType[id] = objType;

    if (objType == 2) playerID = id;
    createObjectGraphics(id, texturePath);

    std::cout << "Created object ID=" << id 
              << " pos=(" << x << "," << y << ")"
              << " sizex=" << sizex << ","
              << " sizey= " << sizey << ")" << std::endl
              << " object type= "<< objType << " " << std::endl
              << " texture=" << texturePath << std::endl;

    game.objectCount++;
    return id;

}

void processInput(GLFWwindow* window, double deltaTime) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS){
        game.positions[playerID].x -= 1* float(deltaTime);
        playerDir = 'L';//left
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS){
        game.positions[playerID].x += 1* float(deltaTime);
        playerDir = 'R';//right
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
        game.positions[playerID].y += 1* float(deltaTime);
        playerDir = 'B';//back
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
        game.positions[playerID].y -= 1* float(deltaTime);
        playerDir = 'F';//front
        }
    
}


float ballsize= 0.05f;
void placeBalls(){
    float x = 0.0f;
    float y = 0.0f;
    for (int i=0; i < 5; i++)
    {
        
        for (int j=0; j < 5; j++)
        {
            if (i+1>j)
            createObject(x + i * 0.085f, y + j * 0.1f, ballsize, ballsize, 3, "../src/textures/ballTexture.png");
        }y -= 0.05f;
    }
    
}



void initGameObjects() {
    memset(&game, 0, sizeof(game));
    
    createObject(0.0f, 0.0f, 0.7f, 0.7f, 1, "../src/textures/aabb.png");
    
    std::cout << createObject(-0.3f, 0, 0.1f,0.1f, 2,  "../src/textures/front/idle_front1.png") << 
    std::endl << game.positions[0].x << " " << game.positions[0].y << std::endl << game.sizes[0].x << std::endl << game.objectCount;
    createObject(0.0f, 0.0f,ballsize, ballsize, 3, "../src/textures/ballTexture.png");
    placeBalls();
}

void ballColision(int objID, int& dir) {
    if (dir >= 360) dir -= 360;
    if (dir < 0) dir += 360;
    if (abs(game.positions[objID].x) + abs(game.vel[objID].x) > 1.0f)
    {
        //game.vel[objID].x *= -1; 
        dir = 180 - dir;
    }
    if (abs(game.positions[objID].y) + abs(game.vel[objID].y) > 1.0f)
    {
        //game.vel[objID].y *= -1;
        dir = 360 - dir;
    }
}

void ballMovement(int objID, int& dir, double deltaTime) {
    game.positions[objID].x += game.vel[objID].x *float(deltaTime) * float(cos(dir*PI/180)); //Перевел градусы в радианы йоу
    game.positions[objID].y += game.vel[objID].y *float(deltaTime) * float(sin(dir*PI/180)); //здесь тоже
    ballColision(objID, dir );  
}

//float FPS(){}



double GetDeltaTime(double time, double oldTime){
    time = glfwGetTime();
    return (time - oldTime);
}

int main()
{
    //начало main----------------------------------------------------------------------------------------------
    glfwSetErrorCallback(error_callback);
    setlocale (LC_ALL, "Russian");
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }

    // Настройка GLFW для OpenGL 3.3 Core Profile---------------------------------------------------------------
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1920, 1080, "Lucky billiard", NULL, NULL);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwSetKeyCallback(window, key_callback);
    glfwMakeContextCurrent(window);
// Инициализация GLAD--------------------------------------------------------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl; 
        return EXIT_FAILURE;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Создание и компиляция шейдеров------------------------------------------------------------------------
    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vertex_shader_text, NULL);
    glCompileShader(vertex_shader);
    check_shader_compile(vertex_shader);

    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_shader_text, NULL);
    glCompileShader(fragment_shader);
    check_shader_compile(fragment_shader);
// Создание шейдерной программы-------------------------------------------------------------------------
    GLuint program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);
    
// Удаляем шейдеры после линковки-------------------------------------------------------------------------
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

glClearColor(0.1f, 0.1f, 0.1f, 1.0f);


loadAllTextures();
    

// Получаем location uniform-переменной--------------------------------------------------------------------------
    GLint mvp_location = glGetUniformLocation(program, "MVP");






        
        playerSize = playerSize / 4;
        playerX = playerX + (playerSize/2);
        

        initGameObjects();




    game.vel[2].x = 0.3f;
    game.vel[2].y = 0.3f;
    int test = 1;
    int dir = 30;



    double time = glfwGetTime();
    double oldTime = time;
    int FPS = 0;
    double deltaTime = 0.1;

//ИГРОВОЙ ЦИИКЛ
// Главный цикл рендеринга---------------------------------------------------------------------------------------
    while (!glfwWindowShouldClose(window)) 
    {
        processInput(window, deltaTime);

        FPS++;


    //Система времени
        time = glfwGetTime();
        deltaTime = GetDeltaTime(time, oldTime);
        oldTime = glfwGetTime();


        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        const float ratio = width / (float)height;
        glViewport(0, 0, width, height);
        
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(program);
        glm::mat4 PlayerModel = glm::mat4(1.0f);
        glm::mat4 projection = glm::ortho(-ratio, ratio, -1.0f, 1.0f, -1.0f, 1.0f);
    glm::mat4 PlayerMVP = projection * PlayerModel;

    
        
        for (int i = 0; i < game.objectCount; i++) {    
            if (game.objType[i] == 3)
                ballMovement(i, dir, deltaTime);
            glBindBuffer(GL_ARRAY_BUFFER, game.VBOs[i]);

            Vertex vertices[4];

        vertices[0] = {{game.positions[i].x - game.sizes[i].x, game.positions[i].y + game.sizes[i].y}, {1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}};
        vertices[1] = {{game.positions[i].x + game.sizes[i].x, game.positions[i].y + game.sizes[i].y}, {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}};
        vertices[2] = {{game.positions[i].x + game.sizes[i].x, game.positions[i].y - game.sizes[i].y}, {1.0f, 1.0f, 1.0f}, {0.0f, 1.0f}};
        vertices[3] = {{game.positions[i].x - game.sizes[i].x, game.positions[i].y - game.sizes[i].y}, {1.0f, 1.0f, 1.0f}, {1.0f, 1.0f}};

        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        // Устанавливаем матрицу в шейдер
        glUniformMatrix4fv(mvp_location, 1, GL_FALSE, glm::value_ptr(PlayerMVP));

        glActiveTexture(GL_TEXTURE0);
        // Привязываем текстуру этого объекта
        glBindTexture(GL_TEXTURE_2D, game.textures[i]);
        
        // Рисуем объект
        
        glBindVertexArray(game.VAOs[i]);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4); 

        }
  


    



//свап буферов-----------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteTextures(24, allTextures);
    //glDeleteTextures(1, &playerTexture);
    glDeleteProgram(program);
    //glDeleteVertexArrays(1, &PlayerVAO);
    //glDeleteBuffers(1, &PlayerVBO);

    glDeleteBuffers(game.objectCount, game.VAOs);
    glDeleteVertexArrays(game.objectCount, game.VBOs);
    glDeleteTextures(game.objectCount, game.textures);

    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;

}


//Задачи:
// *Импортировать компилятор из VS build tools чтобы запускалось без установки Visual Studio Build Tools. Будет проще работать и на будущее лучше влияет
// *Текущий код больше движок, чем игра. Поэтому будет ответвления для бильярда и для игры РПГ.
// *Добавить систему звуков
// *Разбить код на файлы, чтобы было проще работать с отдельными кусочками.
// *Исправить ошибку, когда билд запускается из папки, то все текстуры пропадают, ибо пути относительные и меняются в зависимости от запуска
//
//
//
//
//
//
//