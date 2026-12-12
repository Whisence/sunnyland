#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "src/window.h"
#include "src/GameObject.h"
#include "src/Vertex.h"
#include "src/TextureLoader.h"
#include "src/Cursor.h"
#include "src/shaders.h"
#include "src/TextObject.h"

#include <vector>

#include <string>

#ifdef _WIN32 //Включаем библиотеку windows для ввода и вывода на данный момент.(Если не windows то не включаем)
#define WIN32_LEAN_AND_MEAN //Эта директива облегчает библиотеку windows.h
#include <windows.h>
#endif
static void error_callback(int error, const char* description) {
    std::cerr << "Error: " << description << std::endl; //Колбэк для ошибок
}

int main(){
    #ifdef _WIN32 // Это особая проверка для вывода и ввода из за особенностей Windows, ибо на винде легаси вывод и ввод который плохо поддерживает utf8
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif
    std::cout << "Sunny Land! alpha 0.2" << std::endl; //Вывод названия игры для проверки запуска

    glfwSetErrorCallback(error_callback); //Устанавливаем колбек для ошибок

    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return EXIT_FAILURE;
    }
    Window window(840, 640, "Sunny land!"); //Создания объекта окна из класса окна
    // Проверка библиотек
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

    GLuint shaderprogram = compileShader();
    GLuint shaderprogramforText = compileShaderforText();

    glfwSwapInterval(1);//Настраиваем интервал смены кадров, чтобы не рисовать кадры которые и так не видно.
    Cursor cursor;
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //заполнение экрана цветом

    glfwSetInputMode(window.getWindow(), GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
    int width, height;//создаем переменные для высоты и ширины окна
    std::cout << "cursor size x: " << cursor.size.x << " y: " << cursor.size.y << std::endl;
    cursor.setTexture(loadTexture("../assets/cursor.png"));
    glfwGetFramebufferSize(window.getWindow(), &width, &height);
    
    cursor.updateVertices();


    double mouseX, mouseY;
    std::cout << "cursor size x: " << cursor.size.x << " y: " << cursor.size.y << std::endl;

    while (!glfwWindowShouldClose(window.getWindow()))//Главный цикл. Работает и ждет пока окно не будет закрыто
    {
        
        glfwGetFramebufferSize(window.getWindow(), &width, &height);//получаем размер буфера окна
        glViewport(0, 0, width, height);//создаем вьюпорт для игры
        glClear(GL_COLOR_BUFFER_BIT);//когда берем новый буфер то заполняем его цветом.
        glUseProgram(shaderprogram);

        glfwGetCursorPos(window.getWindow(), &mouseX, &mouseY);

        // Рисуем только контуры (линии) вместо заливки
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        
        cursor.setSize(64.0f *4*window.pixelX, 64.0f * 4*window.pixelY);
        
        cursor.mousePos(mouseX, mouseY, width, height);
        cursor.draw();
        glUseProgram(shaderprogramforText);


        // Можно вернуть обратно на GL_LINE для других объектов, но пока не нужно
        
        glfwSwapBuffers(window.getWindow());//меняем буферы окна (у нас двойная буферизация)
        
        glfwPollEvents();//проверка всех событий по колбеку
    }

    glDeleteProgram(shaderprogram);
    glDeleteProgram(shaderprogramforText);
    return EXIT_SUCCESS;//возвращаем успешный выход из игры
}
