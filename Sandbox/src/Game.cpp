#include "hzpch.h"
#include "Game.h"

Game::Game()
    : Layer("Game"),
      m_Camera(0.0f, 1280.0f, 720.0f, 0.0f),
      m_Position(640.0f, 360.0f),
      m_Size(80.0f, 80.0f),
      m_Color(0.2f, 0.8f, 1.0f, 1.0f),
      m_Speed(400.0f)
{
}
glm::vec4 square_colors[] = {
    {0.95f, 0.32f, 0.11f, 1.0f},
    {0.50f, 0.80f, 0.16f, 1.0f},
    {0.f, 0.68f, 0.94f, 1.0f},
    {0.98f, 0.74f, 0.04f, 1.0}
};
int curr_color = 0;
bool color_change = true;
bool mode_change = true;
bool mode = false;
void Game::OnUpdate(LiteEngine::Timestep ts)
{
    float dt = std::min((float)ts, 0.05f);
    // size = 80, centre = 40, if centre is to za left, when to not dec? left ar, when pos <= 40
    int multiplier = LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT_SHIFT) || LiteEngine::Input::IsKeyPressed(LE_KEY_RIGHT_SHIFT) ? 2 : 1;
    if (mode == 0){
        if (LiteEngine::Input::IsKeyPressed(LE_KEY_A) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT))
        m_Position.x = std::max( m_Position.x - m_Speed * dt * multiplier , 40.0f);
    if (LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_RIGHT))
        m_Position.x = std::min(m_Position.x + m_Speed * dt * multiplier, 1280.0f - 40.0f);
    if (LiteEngine::Input::IsKeyPressed(LE_KEY_W) || LiteEngine::Input::IsKeyPressed(LE_KEY_UP))
        m_Position.y = std::max(m_Position.y - m_Speed * dt * multiplier , 40.0f);
    if (LiteEngine::Input::IsKeyPressed(LE_KEY_S) || LiteEngine::Input::IsKeyPressed(LE_KEY_DOWN))
        m_Position.y = std::min(m_Position.y + m_Speed * dt * multiplier, 720.0f - 40.0f);
    }
    else {
    if (LiteEngine::Input::IsKeyPressed(LE_KEY_A) || LiteEngine::Input::IsKeyPressed(LE_KEY_LEFT))
        m_Position.x -= m_Speed * dt * multiplier;
    if (LiteEngine::Input::IsKeyPressed(LE_KEY_D) || LiteEngine::Input::IsKeyPressed(LE_KEY_RIGHT))
        m_Position.x += m_Speed * dt * multiplier;
    if (LiteEngine::Input::IsKeyPressed(LE_KEY_W) || LiteEngine::Input::IsKeyPressed(LE_KEY_UP))
        m_Position.y -= m_Speed * dt * multiplier;
    if (LiteEngine::Input::IsKeyPressed(LE_KEY_S) || LiteEngine::Input::IsKeyPressed(LE_KEY_DOWN))
        m_Position.y += m_Speed * dt * multiplier;
        // x>=40, x+40<=1280 => x-40>=0, x-40<=1200 => |x-40| <=1200, |y-40| <= 640

    m_Position.x = fmod(m_Position.x - 40 + 1280, 1280) + 40;
    m_Position.y = fmod(m_Position.y - 40 + 720, 720) + 40;
    }

    if (LiteEngine::Input::IsKeyPressed(LE_KEY_M)){
        if (mode_change){
            mode_change = false;
            mode = !mode;
        }
    }
    else {
        mode_change = true;
    }


    if (LiteEngine::Input::IsKeyPressed(LE_KEY_SPACE))
    {if(color_change)
    {
        curr_color++;
        curr_color %= 4;
        m_Color = square_colors[curr_color];
        color_change = false;
    }}
    else color_change = true;

    LiteEngine::RenderCommand::SetClearColor({0.1f, 0.1f, 0.12f, 1.0f});
    LiteEngine::RenderCommand::Clear();

    LiteEngine::Renderer2D::BeginScene(m_Camera);
    LiteEngine::Renderer2D::DrawQuad(m_Position, m_Size, m_Color);
    LiteEngine::Renderer2D::EndScene();
}

/*
    Tasks :
    1) add movement using arrow keys - done
    2) shift key to double movement speed - done
    3) space bar to  change color - done
    4) dont let the sqaure escpe the screen - done
*/