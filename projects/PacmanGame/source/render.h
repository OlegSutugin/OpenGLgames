#pragma once
#include "types.h"
#include <unordered_map>
#include <vector>
#include <GL/glew.h>

class GLFWwindow;

namespace DustPacman
{
class Render final
{
public:
    Render();
    ~Render();

    bool InitWindow(const WindowSettings& windowSettings, const GameSettings& gameSettings);
    GLFWwindow* GetWindow() const;

    void renderAll(const bool& gamestarted, const bool& gameover, const bool& win, const std::vector<Vec2i>* foodPos, const Vec2i& heroPos,
        const std::vector<Vec2i>& enemyLocations) const;
    void setWalls(const std::vector<Vec2i>& walls);

private:
    GLFWwindow* m_window{nullptr};

    GLuint shaderprogramm;
    GLuint
        squareVAO;  // vertex array object -> keeps vertices format settings, tolds GL how to read vbo (f.e. first 3 - pos, second UV,etc.)
    GLuint squareVBO;  // vertex buffer object -> keeps normals, positions, UVs, etc. (stored in VRAM)
    GLuint circleVAO;
    GLuint circleVBO;
    GLuint ghostVAO;
    GLuint ghostVBO;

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

    /*game*/
    std::vector<Vec2i> m_walls{};

    /*settings*/
    RenderSettings m_renderSettings;
    WindowSettings m_windowSettings{};
    GameSettings m_gameSettings;
    int m_windowWidth{0};
    int m_windowHeight{0};
    std::vector<Vec3> m_enemyColors{};

    /*rendering*/
    void drawLevel() const;
    void drawFood(const std::vector<Vec2i>* foodPos) const;
    void drawCellSquare(const Vec2i& position, const Vec3& color) const;
    void drawCellCircle(const Vec2i& position, const Vec3& color, const float& rad) const;
    void drawCellGhost(const Vec2i& position, const Vec3& color) const;
    void drawPacman(const Vec2i& heroPos) const;
    void drawEnemies(const std::vector<Vec2i>& enemyLocations) const;
    void drawStartText() const;
    void drawGameOverText(const bool& win) const;
    void drawGameText(const int& foodleft) const;
    void drawText(const std::string& text, float x, float y, float scale, const Vec3& color) const;
    void drawChar(char c, float x, float y, float scale, const Vec3& color) const;
};
}  // namespace DustPacman