#pragma once
#include "types.h"
#include <unordered_map>
#include <vector>
#include <GL/glew.h>

class GLFWwindow;

namespace DustSnake
{
class Render final
{
public:
    Render();
    ~Render();

    bool InitWindow(const WindowSettings& settings);
    GLFWwindow* GetWindow() const;

    /* game rendering*/
    void renderAll(bool& bGameStarted, bool& bGameOver, int& score, const std::vector<Vec2i> snakeBody, const Vec2i& fruit);

private:
    GLFWwindow* m_window{nullptr};

    GLuint shaderprogramm;
    GLuint VAO;  // vertex array object -> keeps vertices format settings, tolds GL how to read vbo (f.e. first 3 - pos, second UV,etc.)
    GLuint VBO;  // vertex buffer object -> keeps normals, positions, UVs, etc. (stored in VRAM)
    GLuint uOffsetLoc;
    GLuint uScaleLoc;
    GLuint uColorLoc;

    /**
     * layout (location = 0) - glVertexAttribPointer(0, ...) we can insert our data by index zero
     * aPos - initial position for vertex ()
     * uniform - one variable for all vertices
     * gl_Position - is out from method
     */
    std::string vertexShaderSource = R"(#version 330 core
								layout (location = 0) in vec2 aPos;
								uniform	vec2 uOffset;
								uniform	vec2 uScale;

								void main()
								{
									vec2 position = (aPos * uScale) + uOffset;
									gl_Position = vec4(position, 0.0, 1.0);
								}
	)";

    std::string fragmentShaderSource = R"(#version 330 core
								out vec4 FragColor;
								uniform	vec3 uColor;

								void main()
								{
									FragColor = vec4(uColor, 1.0);
								}
	)";
    Vec2i m_lastFruitPosition{};
    Vec3 m_fruitColor{1.f, 1.f, 1.f};

    /*settings*/
    RenderSettings m_renderSettings;
    GameSettings m_gameSettings;
    int m_windowWidth{0};
    int m_windowHeight{0};

    /*rendering*/
    void drawBorder();
    void drawCell(const Vec2i& position, const Vec3& color);
    void drawGameOverText(const int& score);
    void drawStartText();
    void drawSnake(const std::vector<Vec2i> snakeBody);
    void drawFruit(const Vec2i& fruit);
    void changeFruitColor(const Vec2i& fruit);
    void drawScoreText(const int& score);
    void drawText(const std::string& text, float x, float y, float scale, const Vec3& color);
    void drawChar(char c, float x, float y, float scale, const Vec3& color);
};
}  // namespace DustSnake