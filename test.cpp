#include <glad/glad.h>   // Сначала GLAD!
#include <GLFW/glfw3.h>  // Потом GLFW
#include <iostream>

// ─── Размеры окна ────────────────────────────────────
const unsigned int SCR_WIDTH  = 800;
const unsigned int SCR_HEIGHT = 600;

// ─── Исходный код шейдеров (прямо в строках) ────────
// Вершинный шейдер: просто передаёт позицию вершины дальше
const char *vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;   // входной атрибут (координаты)

void main()
{
    gl_Position = vec4(aPos, 1.0);    // устанавливаем позицию вершины
}
)";

// Фрагментный шейдер: задаёт цвет пикселям
const char *fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;                    // выходной цвет

void main()
{
    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f); // оранжевый цвет
}
)";

// ─── Обработка изменения размеров окна ──────────────
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);  // область рисования = всё окно
}

// ─── Главная функция ─────────────────────────────────
int main()
{
    // ---------- 1. Инициализация GLFW ----------
    if (!glfwInit()) {
        std::cerr << "Ошибка инициализации GLFW" << std::endl;
        return -1;
    }
    // Подсказываем, какую версию OpenGL хотим
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // ---------- 2. Создание окна ----------
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
                                          "Простой треугольник",
                                          nullptr, nullptr);
    if (!window) {
        std::cerr << "Не удалось создать окно GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);  // делаем контекст OpenGL текущим

    // ---------- 3. Загрузка функций OpenGL через GLAD ----------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Не удалось инициализировать GLAD" << std::endl;
        return -1;
    }

    // Устанавливаем viewport и обработчик ресайза
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // ---------- 4. Компиляция шейдеров ----------
    // vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    // проверка ошибок компиляции (опустим для краткости, но она нужна)

    // fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // шейдерная программа
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // шейдеры как отдельные объекты больше не нужны
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // ---------- 5. Данные вершин (треугольник) ----------
    float vertices[] = {
        -0.5f, -0.5f, 0.0f,  // левая нижняя
         0.5f, -0.5f, 0.0f,  // правая нижняя
         0.0f,  0.5f, 0.0f   // верхняя
    };

    // ---------- 6. VAO и VBO ----------
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);   // создаём вершинный массив
    glGenBuffers(1, &VBO);        // создаём буфер вершин

    glBindVertexArray(VAO);       // работаем с этим VAO

    glBindBuffer(GL_ARRAY_BUFFER, VBO); // привязали буфер
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); // загружаем данные

    // Объясняем OpenGL, как интерпретировать данные (атрибут 0: 3 float на вершину)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0); // включаем атрибут с индексом 0

    // Теперь можно отвязать VBO и VAO, но VAO хранит настройки, так что оставим отвязанным
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // ---------- 7. Главный цикл рисования ----------
    while (!glfwWindowShouldClose(window))  // пока окно не закроют
    {
        // Очищаем экран цветом (тёмно-синий)
        glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Активируем шейдерную программу
        glUseProgram(shaderProgram);
        // Привязываем VAO (в нём уже хранится VBO и настройки атрибутов)
        glBindVertexArray(VAO);
        // Рисуем треугольник (три вершины)
        glDrawArrays(GL_TRIANGLES, 0, 3);
        // Отвязываем (не обязательно, но хорошая привычка)
        glBindVertexArray(0);

        // Меняем буферы и обрабатываем события
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // ---------- 8. Очистка ресурсов ----------
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
    
}