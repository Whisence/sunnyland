#ifndef WINDOW_H
#define WINDOW_H

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "ObjectManager.h"

class Window{
private:
    bool isWindowed;
    int height;
    int width;
    ObjectManager* objectManagerPtr = nullptr;
    const char* title;
    GLFWwindow* window;
    int windowedX, windowedY, windowedWidth, windowedHeight;
    
public:
    float pixelX = 2.0f/ 640;
    float pixelY = 2.0f/ 420;
    Window(int width, int height, const char* title);
    void windowInit();
    void switchWindowMode();
    GLFWwindow* getWindow() const { return window; }
    int getWidth() {return width;}
    int getHeight() {return height;}
    void connectObjectManager(ObjectManager* objmanager){objectManagerPtr = objmanager;}
    static void keyboardCallback(GLFWwindow* glfwWin, int key, int scancode, int action, int mods);
    static void framebufferSizeCallback(GLFWwindow* glfwWin, int newWidth, int newHeight);
    ~Window();
    void pixelResolution();
    bool getPress();
};

#endif