#include "render.h"
#include <glfw/glfw3.h>

using namespace DustPacman;

namespace Colors
{
const Vec3 White(1.0f, 1.0f, 1.0f);
const Vec3 Black(0.0f, 0.0f, 0.0f);
const Vec3 Red(1.0f, 0.0f, 0.0f);
const Vec3 Green(0.0f, 1.0f, 0.0f);
const Vec3 BrightGreen(0.0f, 0.95f, 0.3f);
const Vec3 DarkGreen(0.0f, 0.7f, 0.1f);
const Vec3 Blue(0.0f, 0.0f, 1.0f);
const Vec3 LightBlue(0.0f, 0.0f, 0.5f);
const Vec3 Yellow(1.0f, 1.0f, 0.0f);
const Vec3 Purple(1.0f, 0.0f, 1.0f);
const Vec3 Cyan(0.0f, 1.0f, 1.0f);
const Vec3 Orange(1.0f, 0.5f, 0.0f);
const Vec3 Pink(1.0f, 0.75f, 0.8f);
const Vec3 Gray(0.3f, 0.3f, 0.3f);
const Vec3 DarkGray(0.25f, 0.25f, 0.25f);
}  // namespace Colors

Render::Render()
{
    //..
}

Render::~Render()
{
    glfwTerminate();

    glDeleteProgram(shaderprogramm);
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);

    m_window = nullptr;
}

bool Render::InitWindow(const WindowSettings& windowSettings, const GameSettings& gameSettings)
{
    if (!glfwInit())
    {
        std::cout << "Error: GLFW intialization failed!" << std::endl;
        return false;
    }

    m_windowSettings = windowSettings;

    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    m_window = glfwCreateWindow(m_windowSettings.windowWidth, m_windowSettings.windowHeight, m_windowSettings.title, nullptr, nullptr);
    if (!m_window)
    {
        std::cout << "Error: GLFW window creation failed!" << std::endl;
        glfwTerminate();
        return false;
    }

    glfwSetWindowPos(m_window, m_windowSettings.xPos, m_windowSettings.yPos);
    m_windowWidth = m_windowSettings.windowWidth;
    m_windowHeight = m_windowSettings.windowHeight;
    glfwMakeContextCurrent(m_window);

    if (glewInit() != GLEW_OK)
    {
        std::cout << "Error: GLew intialization failed!" << std::endl;
        glfwTerminate();
        return false;
    }

    /********   compiling shaders   *********/
    /*vertex Shader*/
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char* vertexShaderCStr = vertexShaderSource.c_str();
    glShaderSource(vertexShader, 1, &vertexShaderCStr, nullptr);
    glCompileShader(vertexShader);

    GLint success;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(vertexShader, 512, nullptr, infoLog);
        std::cerr << "Error:VERTEX_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
    }

    /*fragment Shader*/
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char* fragmentShaderSourceCStr = fragmentShaderSource.c_str();
    glShaderSource(fragmentShader, 1, &fragmentShaderSourceCStr, nullptr);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(fragmentShader, 512, nullptr, infoLog);
        std::cerr << "Error:FRAGMENT_SHADER_COMPILATION_FAILED: " << infoLog << std::endl;
    }

    /*Shader programm*/
    shaderprogramm = glCreateProgram();
    glAttachShader(shaderprogramm, vertexShader);
    glAttachShader(shaderprogramm, fragmentShader);
    glLinkProgram(shaderprogramm);

    glGetProgramiv(shaderprogramm, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(shaderprogramm, 512, nullptr, infoLog);
        std::cerr << "Error:SHADER_PROGRAMM_LINK_FAILED: " << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    /* getting global shader variables from programm */
    uOffsetLoc = glGetUniformLocation(shaderprogramm, "uOffset");
    uScaleLoc = glGetUniformLocation(shaderprogramm, "uScale");
    uColorLoc = glGetUniformLocation(shaderprogramm, "uColor");

    /*buffers*/
    glGenBuffers(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m_renderSettings.c_quadVertices), m_renderSettings.c_quadVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, false, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);  // disable buffer
    glBindVertexArray(0);              // disable buffer

    return true;
}

GLFWwindow* Render::GetWindow() const
{
    return m_window;
}

void Render::renderAll(const std::vector<Vec2i>* foodPos)
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shaderprogramm);
    glBindVertexArray(VAO);

    /*drawing*/
    drawLevel();
    drawFood(foodPos);

    /*end drawing*/

    glBindVertexArray(0);

    glfwSwapBuffers(m_window);
}

void DustPacman::Render::setWalls(const std::vector<Vec2i>& walls)
{
    m_walls = walls;
}

void DustPacman::Render::drawLevel()
{
    Vec3 borderColor = Colors::Blue;

    for (const auto& wall : m_walls)
    {
        drawCellSquare(wall, borderColor);
    }
}

void Render::drawFood(const std::vector<Vec2i>* foodPos)
{
    if (!foodPos) return;

    std::cout << "start food" << std::endl;
    for (const auto food : *foodPos)
    {
        drawCellCircle(food, Colors::Gray, m_gameSettings.c_foodRadius);
    }
}

void Render::drawCellSquare(const Vec2i& position, const Vec3& color)
{
    // Cell center in NDC
    float ndcX = -1.0f + (position.x + 0.5f) * m_gameSettings.c_cellWidth;
    float ndcY = -1.0f + (position.y + 0.5f) * m_gameSettings.c_cellHeight;

    // for slight border
    Vec2 scale(m_gameSettings.c_cellWidth * 0.95f, m_gameSettings.c_cellHeight * 0.95f);

    glUniform3f(uColorLoc, color.r, color.g, color.b);
    glUniform2f(uOffsetLoc, ndcX, -ndcY);
    glUniform2f(uScaleLoc, scale.x, scale.y);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void Render::drawCellCircle(const Vec2i& position, const Vec3& color, const float& rad)
{
   
}
