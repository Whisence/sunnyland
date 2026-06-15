#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "src/window.h"
#include "src/GameObject.h"
#include "src/Vertex.h"


/*
struct vertex{
    glm::vec2 pos; //Координаты позиции
    glm::vec2 tex; //Координаты текстуры
};
*/
static const char* vertexshadertext = 
R"(#version 330 core
uniform mat4 MVP;
in vec2 pos;
in vec2 tposi;
out vec2 tpos;
void main()
{
    gl_Position = vec4(pos, 0.0, 1.0);
    tpos = tposi;
}
)";


static const char* fragmentshadertext =
R"(#version 330 core
out vec4 FragColor;
in vec2 tpos;
uniform sampler2D ourTexture;  // Сэмплер текстуры

void main()
{
    FragColor = texture(ourTexture, tpos);
}
)";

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

static void error_callback(int error, const char* description) {
    std::cerr << "Error: " << description << std::endl; //Колбэк для ошибок
}

int main(){
    
    std::cout << "Sunny Land! 0.1" << std::endl; //Вывод названия игры для проверки запуска

    glfwSetErrorCallback(error_callback); //Устанавливаем колбек для ошибок

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }
    
    Window window(640, 420, "Sunny land!"); //Создания объекта окна из класса окна
    
    // Проверка библиотек
    window.windowInit();//Запуск метода инициализации окна

    if (!window.getWindow()) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return EXIT_FAILURE;//проверка если окно не запустилось
    }

    glfwMakeContextCurrent(window.getWindow());//создаем контекст окна и делаем его активным


    // Инициализация GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return EXIT_FAILURE;//инициализируем GLAD и проверяем на ошибку 
    }

    glEnable(GL_BLEND);//Включаем GL_BLEND чтобы цвета могли смешиваться по Z
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);//разрешаем смешивать цвета по прозрачности объектов

    GLuint vertexshader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexshader, 1, &vertexshadertext, NULL);
    glCompileShader(vertexshader);
    check_shader_compile(vertexshader);

    GLuint fragmentshader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentshader, 1, &fragmentshadertext, NULL);
    glCompileShader(fragmentshader);
    check_shader_compile(fragmentshader);
    //шейдерная программа
    GLuint shaderprogram = glCreateProgram();
    glAttachShader(shaderprogram, vertexshader);
    glAttachShader(shaderprogram, fragmentshader);
    glLinkProgram(shaderprogram);
    GLint success;
    glGetProgramiv(shaderprogram, GL_LINK_STATUS, &success);
        if (!success) {
            char infoLog[512];
            glGetProgramInfoLog(shaderprogram, 512, NULL, infoLog);
            std::cerr << "Shader linking failed:\n" << infoLog << std::endl;
            }
    //удаляем шейдеры после линковки
    glDeleteShader(vertexshader);
    glDeleteShader(fragmentshader);

    glfwSwapInterval(1);//Настраиваем интервал смены кадров, чтобы не рисовать кадры которые и так не видно.



    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //заполнение экрана цветом

    while (!glfwWindowShouldClose(window.getWindow()))//Главный цикл. Работает и ждет пока окно не будет закрыто
    {
        int width, height;//создаем переменные для высоты и ширины окна
        glfwGetFramebufferSize(window.getWindow(), &width, &height);//получаем размер буфера окна
        glViewport(0, 0, width, height);//создаем вьюпорт для игры
        glClear(GL_COLOR_BUFFER_BIT);//когда берем новый буфер то заполняем его цветом.
        glUseProgram(shaderprogram);


        
        glfwSwapBuffers(window.getWindow());//меняем буферы окна (у нас двойная буферизация)
        
        glfwPollEvents();//проверка всех событий по колбеку
    }


    glDeleteProgram(shaderprogram);
    glfwTerminate(); //Удаляем из памяти glfw
    return EXIT_SUCCESS;//возвращаем успешный выход из игры
}