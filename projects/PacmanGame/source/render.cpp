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
    glDeleteBuffers(1, &squareVBO);
    glDeleteBuffers(1, &circleVBO);
    glDeleteVertexArrays(1, &squareVAO);
    glDeleteVertexArrays(1, &circleVAO);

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
    m_enemyColors = {Colors::Red, Colors::Cyan, Colors::Orange};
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
    /*square*/
    glGenVertexArrays(1, &squareVAO);
    glGenBuffers(1, &squareVBO);
    glBindVertexArray(squareVAO);
    glBindBuffer(GL_ARRAY_BUFFER, squareVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m_renderSettings.c_quadVertices), m_renderSettings.c_quadVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, false, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);  // disable buffer
    glBindVertexArray(0);              // disable buffer

    /*circle*/
    glGenVertexArrays(1, &circleVAO);
    glGenBuffers(1, &circleVBO);
    glBindVertexArray(circleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, circleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m_renderSettings.c_circleVertices), m_renderSettings.c_circleVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, false, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    /*ghost*/
    glGenVertexArrays(1, &ghostVAO);
    glGenBuffers(1, &ghostVBO);
    glBindVertexArray(ghostVAO);
    glBindBuffer(GL_ARRAY_BUFFER, ghostVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(m_renderSettings.c_ghostVertices), m_renderSettings.c_ghostVertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, false, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    return true;
}

GLFWwindow* Render::GetWindow() const
{
    return m_window;
}

void Render::renderAll(const bool& gamestarted, const bool& gameover, const bool& win, const std::vector<Vec2i>* foodPos,
    const Vec2i& heroPos, const std::vector<Vec2i>& EnemyLocations) const
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shaderprogramm);

    /*drawing*/
    if (!gamestarted)
    {
        drawStartText();
    }

    if (gameover)
    {
        drawGameOverText(win);
    }

    if (gamestarted && !gameover)
    {
        drawLevel();
        drawFood(foodPos);
        drawGameText(foodPos->size());
        drawPacman(heroPos);
        drawEnemies(EnemyLocations);
    }

    /*end drawing*/

    glBindVertexArray(0);

    glfwSwapBuffers(m_window);
}

void DustPacman::Render::setWalls(const std::vector<Vec2i>& walls)
{
    m_walls = walls;
}

void DustPacman::Render::drawPacman(const Vec2i& heroPos) const
{
    glBindVertexArray(circleVAO);

    drawCellCircle(heroPos, Colors::Yellow, m_gameSettings.c_pacmanRadius);

    glBindVertexArray(0);
}

void DustPacman::Render::drawEnemies(const std::vector<Vec2i>& enemyLocations) const
{
    glBindVertexArray(ghostVAO);
    int i = 0;

    while (i < 3)
    {
        drawCellGhost(enemyLocations[i], m_enemyColors[i]);
        i++;
    }
    glBindVertexArray(0);
}

void DustPacman::Render::drawStartText() const
{
    glBindVertexArray(squareVAO);
    drawText("PACMAN GAME", 0.0f, 0.3f, 0.016f, Colors::Green);
    drawText("Press enter key", 0.0f, 0.0f, 0.01f, Colors::Gray);
    drawText("to start the game", 0.0f, -0.1f, 0.01f, Colors::Gray);
    glBindVertexArray(0);
}

void DustPacman::Render::drawGameOverText(const bool& win) const
{
    glBindVertexArray(squareVAO);
    const Vec3 goColor = win ? Colors::BrightGreen : Colors::Red;
    const std::string goText = win ? "you win!!" : "you lose!!";

    drawText("Game over!", 0.0f, 0.3f, 0.018f, goColor);

    drawText(goText, 0.0f, 0.0f, 0.01f, goColor);

    drawText("press r to restart", 0.0f, -0.2f, 0.01f, Colors::Gray);
    glBindVertexArray(0);
}

void DustPacman::Render::drawGameText(const int& foodleft) const
{
    glBindVertexArray(squareVAO);
    std::string scoreText = "food left: " + std::to_string(foodleft);
    drawText(scoreText, 0.0f, 0.95f, 0.008f, Colors::White);
    glBindVertexArray(0);
}

void DustPacman::Render::drawText(const std::string& text, float x, float y, float scale, const Vec3& color) const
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

void DustPacman::Render::drawChar(char c, float x, float y, float scale, const Vec3& color) const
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

void DustPacman::Render::drawLevel() const
{
    Vec3 borderColor = Colors::Blue;

    glBindVertexArray(squareVAO);

    for (const auto& wall : m_walls)
    {
        drawCellSquare(wall, borderColor);
    }

    glBindVertexArray(0);
}

void Render::drawFood(const std::vector<Vec2i>* foodPos) const
{
    if (!foodPos) return;

    glBindVertexArray(circleVAO);

    for (const auto food : *foodPos)
    {
        drawCellCircle(food, Colors::Gray, m_gameSettings.c_foodRadius);
    }

    glBindVertexArray(0);
}

void Render::drawCellSquare(const Vec2i& position, const Vec3& color) const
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

void Render::drawCellCircle(const Vec2i& position, const Vec3& color, const float& rad) const
{
    // Cell center in NDC
    float ndcX = -1.0f + (position.x + 0.5f) * m_gameSettings.c_cellWidth;
    float ndcY = -1.0f + (position.y + 0.5f) * m_gameSettings.c_cellHeight;

    float scale = rad;

    glUniform3f(uColorLoc, color.r, color.g, color.b);
    glUniform2f(uOffsetLoc, ndcX, -ndcY);
    glUniform2f(uScaleLoc, scale, scale);  // scaleX == scaleY

    // drawing "circle"
    glDrawArrays(GL_TRIANGLE_FAN, 0, 2 + 9);
}

void DustPacman::Render::drawCellGhost(const Vec2i& position, const Vec3& color) const
{
    // Cell center in NDC
    float ndcX = -1.0f + (position.x + 0.5f) * m_gameSettings.c_cellWidth;
    float ndcY = -1.0f + (position.y + 0.5f) * m_gameSettings.c_cellHeight;

    float scaleX = m_gameSettings.c_cellWidth * 0.85f;
    float scaleY = m_gameSettings.c_cellHeight * 0.85f;

    glUniform3f(uColorLoc, color.r, color.g, color.b);
    glUniform2f(uOffsetLoc, ndcX, -ndcY);
    glUniform2f(uScaleLoc, scaleX, scaleY);

    const int vertexCount = sizeof(m_renderSettings.c_ghostVertices) / (2 * sizeof(float));
    glDrawArrays(GL_TRIANGLE_FAN, 0, vertexCount);
}
