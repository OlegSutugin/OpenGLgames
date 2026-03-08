#include "render.h"
#include <glfw/glfw3.h>

using namespace DustSnake;

namespace Colors
{
const Vec3 White(1.0f, 1.0f, 1.0f);
const Vec3 Black(0.0f, 0.0f, 0.0f);
const Vec3 Red(1.0f, 0.0f, 0.0f);
const Vec3 Green(0.0f, 1.0f, 0.0f);
const Vec3 BrightGreen(0.0f, 0.95f, 0.3f);
const Vec3 DarkGreen(0.0f, 0.7f, 0.1f);
const Vec3 Blue(0.0f, 0.0f, 1.0f);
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

bool Render::InitWindow(const WindowSettings& settings)
{
    if (!glfwInit())
    {
        std::cout << "Error: GLFW intialization failed!" << std::endl;
        return false;
    }

    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    m_window = glfwCreateWindow(settings.windowWidth, settings.windowHeight, settings.title, nullptr, nullptr);
    if (!m_window)
    {
        std::cout << "Error: GLFW window creation failed!" << std::endl;
        glfwTerminate();
        return false;
    }

    glfwSetWindowPos(m_window, settings.xPos, settings.yPos);
    m_windowWidth = settings.windowWidth;
    m_windowHeight = settings.windowHeight;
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

void Render::renderAll(bool& bGameStarted, bool& bGameOver, int& score, const std::vector<Vec2i> snakeBody, const Vec2i& fruit)
{
    (!bGameStarted || bGameOver) ? glClearColor(0.0f, 0.0f, 0.0f, 1.f) : glClearColor(0.15f, 0.15f, 0.15f, 1.f);

    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shaderprogramm);
    glBindVertexArray(VAO);

    if (!bGameStarted)
    {
        drawStartText();
    }

    if (bGameOver)
    {
        drawGameOverText(score);
    }

    if (bGameStarted && !bGameOver)
    {
        drawBorder();
        drawSnake(snakeBody);
        drawFruit(fruit);
        drawScoreText(score);
    }

    glBindVertexArray(0);

    glfwSwapBuffers(m_window);
}

void DustSnake::Render::drawBorder()
{
    Vec3 gridColor(0.25f, 0.3f, 0.35f);
    for (int x = 0; x < m_gameSettings.c_gridWidth; x++)
    {
        for (int y = 0; y < m_gameSettings.c_gridHeight; y++)
        {
            if ((x + y) % 2 == 0) drawCell(Vec2i(x, y), gridColor);
        }
    }
}

void DustSnake::Render::drawCell(const Vec2i& position, const Vec3& color)
{
    // calculate position in NDS[-1,1]
    Vec2 offset(-1.f + position.x * m_gameSettings.c_cellWidth + m_gameSettings.c_cellWidth * 0.5f,
        -1.f + position.y * m_gameSettings.c_cellHeight + m_gameSettings.c_cellHeight * 0.5f);

    // applyscaling to fit cell a bit smaller to grid effect
    Vec2 scale(m_gameSettings.c_cellWidth * 0.9f, m_gameSettings.c_cellHeight * 0.9f);

    // drawing cell
    glUniform3f(uColorLoc, color.r, color.g, color.b);
    glUniform2f(uOffsetLoc, offset.x, offset.y);
    glUniform2f(uScaleLoc, scale.x, scale.y);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void DustSnake::Render::drawGameOverText(const int& score)
{
    // TODO: scores
    drawText("Game over!", 0.0f, 0.3f, 0.018f, Colors::Red);

    drawText("you earned", 0.0f, 0.0f, 0.01f, Colors::Gray);
    drawText(std::to_string(score), 0.0f, -0.1f, 0.01f, Colors::Green);

    drawText("press r to restart", 0.0f, -0.2f, 0.01f, Colors::Gray);
}

void DustSnake::Render::drawStartText()
{
    drawText("SNAKE GAME", 0.0f, 0.3f, 0.018f, Colors::Red);
    drawText("Press enter key", 0.0f, 0.0f, 0.01f, Colors::Gray);
    drawText("to start the game", 0.0f, -0.1f, 0.01f, Colors::Gray);
}

void DustSnake::Render::drawSnake(const std::vector<Vec2i> snakeBody)
{
    const Vec3 headColor(Colors::BrightGreen);
    const Vec3 bodyColor(Colors::DarkGreen);

    // Draw snake body
    for (size_t i = 1; i < snakeBody.size(); i++)
    {
        // Create a gradient effect for the snake body
        float factor = static_cast<float>(i) / snakeBody.size();
        Vec3 segmentColor(
            bodyColor.r * (1.0f - factor) + 0.1f * factor, bodyColor.g * (1.0f - factor) + 0.8f * factor, bodyColor.b * (1.0f - factor));
        drawCell(snakeBody[i], segmentColor);
    }

    drawCell(snakeBody[0], headColor);
}

void DustSnake::Render::drawScoreText(const int& score)
{
    std::string scoreText = "SCORE: " + std::to_string(score);
    drawText(scoreText, 0.0f, 0.9f, 0.008f, Colors::White);
}

void DustSnake::Render::drawText(const std::string& text, float x, float y, float scale, const Vec3& color)
{
    float charWidth = m_renderSettings.c_fontWidth * scale;
    float spacing = m_renderSettings.c_fontSpacing * scale;
    float totalWidth = (text.length() - 1) * (charWidth + spacing) - spacing / 2.f;

    float startX = x - totalWidth / 2.0f;

    for (size_t i = 0; i < text.size(); i++)
    {
        drawChar(text[i], startX + i * (charWidth + spacing), y, scale, color);
    }
}

void DustSnake::Render::drawChar(char c, float x, float y, float scale, const Vec3& color)
{
    // Convert to uppercase
    c = std::toupper(c);

    // Find character in font map
    auto it = m_renderSettings.textMap.find(c);
    if (it == m_renderSettings.textMap.end())
    {
        // Default to space if character not found
        it = m_renderSettings.textMap.find(' ');
    }

    const std::vector<uint8_t>& bitmap = it->second;

    // Draw each pixel of the character
    float charWidth = m_renderSettings.c_fontWidth * scale;
    float charHeight = m_renderSettings.c_fontHeight * scale;

    for (int i = 0; i < m_renderSettings.c_fontHeight; i++)
    {
        for (int j = 0; j < m_renderSettings.c_fontWidth; j++)
        {
            if (bitmap[i * m_renderSettings.c_fontWidth + j])
            {
                Vec2 offset(x + j * scale - charWidth / 2.0f, y - i * scale + charHeight / 2.0f);

                glUniform3f(uColorLoc, color.r, color.g, color.b);
                glUniform2f(uOffsetLoc, offset.x, offset.y);
                glUniform2f(uScaleLoc, scale, scale);
                glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
            }
        }
    }
}

void Render::drawFruit(const Vec2i& fruit)
{
    changeFruitColor(fruit);
    drawCell(fruit, m_fruitColor);
}

void Render::changeFruitColor(const Vec2i& fruit)
{
    if (m_lastFruitPosition == fruit) return;

    // new fruit
    m_lastFruitPosition = fruit;

    const std::vector<Vec3> fruitColors = {
        Colors::Red, Colors::Blue, Colors::Yellow, Colors::Pink, Colors::Cyan, Colors::Purple, Colors::Orange};

    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dist(0, fruitColors.size() - 1);

    Vec3 newColor;
    do
    {
        newColor = fruitColors[dist(gen)];
    } while (newColor == m_fruitColor);

    m_fruitColor = newColor;
}
