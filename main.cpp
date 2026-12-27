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
#include "src/ObjectManager.h"
//#include "src/AssetsManager.h"
#include "src/BuildMode.h"
#include <vector>
#include <string>

#ifdef _WIN32 //Включаем библиотеку windows для ввода и вывода на данный момент.(Если не windows то не включаем)
#define WIN32_LEAN_AND_MEAN //Эта директива облегчает библиотеку windows.h
#include <windows.h>
#endif
#include "src/AssetsManager.h"
static void error_callback(int error, const char* description) {
    std::cerr << "Error: " << description << std::endl; //Колбэк для ошибок
}
//Тест для вывода cout с помощью перегрузки ostream
std::ostream& operator<<(std::ostream& os, const GameObject& o){
    os << "Игровой объект\n"<<
    "Позиция x: " << o.pos.x << " в y: " << o.pos.y <<
    "\n Размер x: " << o.size.x << " в y: " << o.size.y <<
    "\n Размер в пикселях x: " << o.width << " в y: " << o.height <<
    "\n";
    return os;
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
    
    //glUseProgram(objManager.shaderprogram);
    glfwMakeContextCurrent(window.getWindow());//создаем контекст окна и делаем его активным
    
    // Инициализация GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return EXIT_FAILURE;//инициализируем GLAD и проверяем на ошибку 
    }

    glEnable(GL_BLEND);//Включаем GL_BLEND чтобы цвета могли смешиваться по Z
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);//разрешаем смешивать цвета по прозрачности объектов

    //GLuint shaderprogram = compileShader();
    //GLuint shaderprogramforText = compileShaderforText();
    glfwSwapInterval(1);//Настраиваем интервал смены кадров, чтобы не рисовать кадры которые и так не видно.
    
    ObjectManager objManager;
    window.connectObjectManager(&objManager);
    objManager.initshaders();
    
    
    
    GLuint fontTexture = loadTexture(asset("font3.png"));
    
    Cursor cursor; cursor.setPixelSize(64*4, 64*4); objManager.addInterface(cursor);
    TextObject text(u"Hello Everybody", 0, 0, glm::vec4(1.0f,1.0f,0.0f,1.0f)); 
    TextObject test(u"Mouse pos X:", 0, -128, glm::vec4(0.0f,1.0f,1.0f,1.0f)); 
    text.setTexture(fontTexture);
    test.setTexture(fontTexture);
    objManager.addInterface(text);
    objManager.addInterface(test);

    std::cout << cursor;
    std::vector <GameObject> tiles;
    GLuint grassTexture = loadTexture(asset("grass1.png"));
    GLuint tileTexture = loadTexture(asset("tile.png"));
    for (int i=0; i<64; i++){
        GameObject Tile; Tile.setPixelSize(64,64); Tile.setPixelPos(i%8*64,i/8*64); 
        Tile.setTexture(grassTexture);
        tiles.push_back(Tile);
        //std::cout << Tile;
    }
    for (auto& tile : tiles){
        objManager.addObject(tile);
    }
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //заполнение экрана цветом

    glfwSetInputMode(window.getWindow(), GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
    int width, height;//создаем переменные для высоты и ширины окна
    cursor.setTexture(loadTexture(asset("cursor.png")));   //"../assets/cursor.png"
    glfwGetFramebufferSize(window.getWindow(), &width, &height);
    
    cursor.updateVertices();
    std::cout << "Размер int: "<< sizeof(int)<< "\n";
    std::cout << "Размер float: "<< sizeof(float)<< "\n";
    std::cout << "Размер double: "<< sizeof(double)<< "\n";
    std::cout << "Размер GameObject: "<< sizeof(GameObject)<< "\n";
    std::cout << "Размер Cursor: "<< sizeof(Cursor)<< "\n";
    std::cout << "Размер Window: "<< sizeof(Window)<< "\n";
    std::cout << "Размер SymbolObject: "<< sizeof(SymbolObject)<< "\n";
    std::cout << "Размер TextObject: "<< sizeof(TextObject)<< "\n";
    std::cout << "Размер ObjectManager: "<< sizeof(ObjectManager)<< "\n";
    double mouseX, mouseY;
    std::cout << BUILD_MODE <<std::endl;
    objManager.resize_repos(window.pixelX,window.pixelY);
    test.changeText(u"Aboba");
    //objManager.addInterface(test);
    while (!glfwWindowShouldClose(window.getWindow()))//Главный цикл. Работает и ждет пока окно не будет закрыто
    {
        
        glClear(GL_COLOR_BUFFER_BIT);//когда берем новый буфер то заполняем его цветом.
        //glUseProgram(shaderprogram);
        
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        
        glfwGetCursorPos(window.getWindow(), &mouseX, &mouseY);
        cursor.mousePos(mouseX, mouseY, window.getWidth(), window.getHeight());
        //glUseProgram(shaderprogramforText);

        /*for (auto& tile : tiles){
            tile.draw();
        }int i =0;
        for (auto& tile : tiles){
        tile.setPosition((i%8)*window.pixelX*64,(i/8)*window.pixelY*64); 
        i++;
        }*/
        
        // Можно вернуть обратно на GL_LINE для других объектов, но пока не нужно
        objManager.updateAll();
        glfwSwapBuffers(window.getWindow());
        
        glfwPollEvents();//проверка всех событий по колбеку
    }
    objManager.killshaders();
    //glDeleteProgram(shaderprogram);
    //glDeleteProgram(shaderprogramforText);
    return EXIT_SUCCESS;//возвращаем успешный выход из игры
}
