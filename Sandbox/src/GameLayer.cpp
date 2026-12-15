#include "hzpch.h"
#include "GameLayer.h"

GameLayer::GameLayer()
	: Layer("GameLayer"), m_Camera(0.0f, 1280.0f, 720.0f, 0.0f)
{
}

void GameLayer::OnAttach()
{
	// use any texture you want
	LiteEngine::Ref<LiteEngine::Texture2D> ball = LiteEngine::Texture2D::Create("assets/textures/ball.png");
	LiteEngine::Ref<LiteEngine::Texture2D> block = LiteEngine::Texture2D::Create("assets/textures/block.png");
	// inspect what Ref here is (also study about smart pointers in C++) 
	
	// also see why we need to pass just this small file path and not preface it as "SandBox/assets/textures/ball.png", for this
	// you can right click on Sandbox on the solution explorer -> properties -> debugging -> see the working directly already set to sandbox

	m_Player = GameObject({ 640.0f, 360.0f }, { 70.0f, 70.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, ball);
    // m_Player.Velocity = {1.0,1.0};
	m_Objects.push_back(GameObject({ 400.0f, 200.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f }, block));
	m_Objects.push_back(GameObject({ 800.0f, 200.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f }, block));
}

Direction VectorDirection(glm::vec2 target)
{
    glm::vec2 compass[] = {
        glm::vec2(0.0f, 1.0f),	// up
        glm::vec2(1.0f, 0.0f),	// right
        glm::vec2(0.0f, -1.0f),	// down
        glm::vec2(-1.0f, 0.0f)	// left
    };
    float max = 0.0f;
    unsigned int best_match = -1;
    for (unsigned int i = 0; i < 4; i++)
    {
        float dot_product = glm::dot(glm::normalize(target), compass[i]);
        if (dot_product > max)
        {
            max = dot_product;
            best_match = i;
        }
    }
    return (Direction)best_match;
}  

Collision CheckCollisions(GameObject &ball, GameObject &obj)
{
    glm::vec2 diff(ball.Position - obj.Position);
    glm::vec2 centreObj(obj.Size.x/2.0, obj.Size.y/2.0);
    glm::vec2 nearest = glm::clamp(diff, -centreObj, centreObj) + obj.Position;
    glm::vec2 difference = nearest - ball.Position;
        if (glm::length(difference) <= ball.Size.x/2.0)
        return std::make_tuple(true, VectorDirection(difference), difference);
    else
        return std::make_tuple(false, UP, glm::vec2(0.0f, 0.0f));
}

void DoCollisions(std::vector<GameObject> &m_Objects, GameObject &m_Player, float damping_constant)
{
    for (GameObject &box: m_Objects)
    {
            Collision collision = CheckCollisions(m_Player, box);
            if (std::get<0>(collision)) // if collision is true
            {

                Direction dir = std::get<1>(collision);
                glm::vec2 diff_vector = std::get<2>(collision);
                if (dir == LEFT || dir == RIGHT) // horizontal collision
                {
                    m_Player.Velocity.x = -m_Player.Velocity.x; // reverse horizontal velocity
                    // relocate
                    float penetration = m_Player.Size.x/2.0 - std::abs(diff_vector.x);
                    if (dir == LEFT)
                        m_Player.Position.x += penetration; // move ball to right
                    else
                        m_Player.Position.x -= penetration; // move ball to left;
                }
                else // vertical collision
                {
                    m_Player.Velocity.y = -m_Player.Velocity.y; // reverse vertical velocity
                    // relocate
                    float penetration = m_Player.Size.x/2.0 - std::abs(diff_vector.y);
                    if (dir == UP)
                        m_Player.Position.y -= penetration; // move ball back up
                    else
                        m_Player.Position.y += penetration; // move ball back down
                }
                            m_Player.Velocity.x *= damping_constant;
                            m_Player.Velocity.y *= damping_constant;
            }

    }
}   
		// inline static bool IsMouseButtonPressed(int button) { return s_Instance->IsMouseButtonPressedImpl(button); }
		// inline static std::pair<float,float> GetMousePosition() { return s_Instance->GetMousePositionImpl(); }
std::pair<float,float>  previous_pos = {0.0,0.0};
bool initial = true;
bool pressed = false;
float time_passed = 0.0;
void GameLayer::OnUpdate(LiteEngine::Timestep ts)
{
	float dt = std::min((float)ts, 0.05f);

	float speed = 400.0f;
	// m_Player.Velocity = { 0.0f, 0.0f };

	// if (LiteEngine::Input::IsKeyPressed(LE_KEY_A)) m_Player.Velocity.x = -speed;
	// if (LiteEngine::Input::IsKeyPressed(LE_KEY_D)) m_Player.Velocity.x =  speed;
	// if (LiteEngine::Input::IsKeyPressed(LE_KEY_W)) m_Player.Velocity.y = -speed;
	// if (LiteEngine::Input::IsKeyPressed(LE_KEY_S)) m_Player.Velocity.y =  speed;

	m_Player.Update(dt);

    glm::vec2 half_size_player (m_Player.Size.x/2.0, m_Player.Size.y/2.0);
     m_Player.Position = glm::clamp(m_Player.Position, half_size_player, glm::vec2(1280.0,720.0)-half_size_player);
    if (m_Player.Position.x<=half_size_player.x || m_Player.Position.x>=1280-half_size_player.x) m_Player.Velocity.x *=-1;
    if (m_Player.Position.y<=half_size_player.y || m_Player.Position.y>=720-half_size_player.y) m_Player.Velocity.y *=-1;
	for (auto& obj : m_Objects)
	{
		obj.Update(dt);
	}
    DoCollisions(m_Objects,m_Player,.9);

    if(initial){
        if(!pressed&&LiteEngine::Input::IsMouseButtonPressed(0)){pressed=true;previous_pos = LiteEngine::Input::GetMousePosition();}
        else if (pressed&&!LiteEngine::Input::IsMouseButtonPressed(0)){
            m_Player.Velocity.x = (LiteEngine::Input::GetMousePosition().first-previous_pos.first)/((5000000000*time_passed==0)?1:dt);
            m_Player.Velocity.y = (LiteEngine::Input::GetMousePosition().second-previous_pos.second)/((500000000*time_passed==0)?1:dt);
            initial=false;
            // std::cout<<"time_passed"<<time_passed<<std::endl;
        }
        else if (pressed&&LiteEngine::Input::IsMouseButtonPressed(0))time_passed+=dt;

    }
	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	LiteEngine::Renderer2D::BeginScene(m_Camera);

	for (auto& obj : m_Objects)
		obj.Draw();

	m_Player.Draw();

	LiteEngine::Renderer2D::EndScene();
    
}

void GameLayer::OnEvent(LiteEngine::Event& e)
{
	if (e.GetEventType() == LiteEngine::EventType::KeyPressed)
	{
		LiteEngine::KeyPressedEvent& keyEvent = static_cast<LiteEngine::KeyPressedEvent&>(e);
	}
}

