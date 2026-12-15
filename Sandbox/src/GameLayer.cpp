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

	m_Ball = GameObject({ 640.0f, 360.0f }, { 70.0f, 70.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, ball);
    // m_Ball.Velocity = {1.0,1.0};
    m_Player = GameObject({ 640.0f, 670.0f }, { 80.0f, 80.0f }, { 0.3f, 0.9f, 0.4f, 1.0f }, block);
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

void DoCollisionsCR(std::vector<GameObject> &m_Objects, GameObject &m_Ball, float damping_constant)
{
    for (GameObject &box: m_Objects)
    {
            Collision collision = CheckCollisions(m_Ball, box);
            if (std::get<0>(collision)) // if collision is true
            {

                Direction dir = std::get<1>(collision);
                glm::vec2 diff_vector = std::get<2>(collision);
                if (dir == LEFT || dir == RIGHT) // horizontal collision
                {
                    m_Ball.Velocity.x = -m_Ball.Velocity.x; // reverse horizontal velocity
                    // relocate
                    float penetration = m_Ball.Size.x/2.0 - std::abs(diff_vector.x);
                    if (dir == LEFT)
                        m_Ball.Position.x += penetration; // move ball to right
                    else
                        m_Ball.Position.x -= penetration; // move ball to left;
                }
                else // vertical collision
                {
                    m_Ball.Velocity.y = -m_Ball.Velocity.y; // reverse vertical velocity
                    // relocate
                    float penetration = m_Ball.Size.x/2.0 - std::abs(diff_vector.y);
                    if (dir == UP)
                        m_Ball.Position.y -= penetration; // move ball back up
                    else
                        m_Ball.Position.y += penetration; // move ball back down
                }
                            m_Ball.Velocity.x *= damping_constant;
                            m_Ball.Velocity.y *= damping_constant;
            }

    }
}   

void HandleCollisionRR(GameObject &player, std::vector<GameObject> &obstacles){

{
    glm::vec2 player_half_size = {player.Size.x/2.0, player.Size.y/2.0};
    for(auto obstacle:obstacles){
            glm::vec2 obstacle_half_size = {obstacle.Size.x/2.0, obstacle.Size.y/2.0};
            float dx = obstacle.Position.x - player.Position.x;
        float dy = obstacle.Position.y - player.Position.y;

        float overlap_x = (player_half_size.x + obstacle_half_size.x) - std::abs(dx);
        float overlap_y = (player_half_size.y + obstacle_half_size.y) - std::abs(dy);

    if (overlap_x>0 && overlap_y>0){
        if(overlap_x < overlap_y)
            {
                if(player.Position.x <= obstacle.Position.x)
                    player.Position.x = obstacle.Position.x-obstacle_half_size.x-player_half_size.x;
                else
                    player.Position.x = obstacle.Position.x+obstacle_half_size.x+player_half_size.x;
            }
            else
            {
                if(player.Position.y <= obstacle.Position.y)
                    player.Position.y = obstacle.Position.y-obstacle_half_size.y-player_half_size.y;
                else
                    player.Position.y = obstacle.Position.y+obstacle_half_size.y+player_half_size.y;
            }
        }
        player.Position.x = glm::clamp(player.Position.x, player_half_size.x, 1280.0f - player_half_size.x);
        player.Position.y = glm::clamp(player.Position.y, player_half_size.y, 720.0f - player_half_size.y);
    }
}  
}

std::pair<float,float>  previous_pos = {0.0,0.0};
bool initial = true;
bool paused = false;
bool pressed = false;
float time_passed = 0.0;
void GameLayer::OnUpdate(LiteEngine::Timestep ts)
{
	float dt = std::min((float)ts, 0.05f);

	float const ball_speed = 400.0f;
	float const player_speed = 400.0f;

	if(!paused){m_Ball.Update(dt);m_Player.Update(dt);}

    glm::vec2 half_size_ball (m_Ball.Size.x/2.0, m_Ball.Size.y/2.0);
    glm::vec2 half_size_player (m_Player.Size.x/2.0, m_Player.Size.y/2.0);
     m_Ball.Position = glm::clamp(m_Ball.Position, half_size_ball, glm::vec2(1280.0,720.0)-half_size_ball);
     m_Player.Position = glm::clamp(m_Player.Position, half_size_player, glm::vec2(1280.0,720.0)-half_size_player);
    if (m_Ball.Position.x<=half_size_ball.x || m_Ball.Position.x>=1280-half_size_ball.x) m_Ball.Velocity.x *=-1;
    if (m_Ball.Position.y<=half_size_ball.y || m_Ball.Position.y>=720-half_size_ball.y) m_Ball.Velocity.y *=-1;
	for (auto& obj : m_Objects)
	{
		obj.Update(dt);
	}
    DoCollisionsCR(m_Objects,m_Ball,.9);
    std::vector<GameObject> playerObjects = {m_Player};
    DoCollisionsCR(playerObjects,m_Ball,.9);
    HandleCollisionRR(m_Player,m_Objects);
    m_Player.Update(dt);

    if(initial){
        if(!pressed&&LiteEngine::Input::IsMouseButtonPressed(0)){pressed=true;previous_pos = LiteEngine::Input::GetMousePosition();}
        else if (pressed&&!LiteEngine::Input::IsMouseButtonPressed(0)){
            glm::vec2 velocity(LiteEngine::Input::GetMousePosition().first-previous_pos.first,LiteEngine::Input::GetMousePosition().second-previous_pos.second);
            velocity=glm::normalize(velocity);
            velocity*=ball_speed;
            m_Ball.Velocity = velocity;
            initial=false;
            std::cout<<"POSITIONS: "<<LiteEngine::Input::GetMousePosition().first<<" "<<LiteEngine::Input::GetMousePosition().second;
        }
    }
    else if(!paused){
    m_Player.Velocity = { 0.0f, 0.0f };
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_A)) m_Player.Velocity.x = -player_speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_D)) m_Player.Velocity.x =  player_speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_W)) m_Player.Velocity.y = -player_speed;
	if (LiteEngine::Input::IsKeyPressed(LE_KEY_S)) m_Player.Velocity.y =  player_speed;
    }
	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();

	LiteEngine::Renderer2D::BeginScene(m_Camera);

	for (auto& obj : m_Objects)
		obj.Draw();

	m_Ball.Draw();
    m_Player.Draw();
	LiteEngine::Renderer2D::EndScene();
    
}

void GameLayer::OnEvent(LiteEngine::Event& e)
{
	if (e.GetEventType() == LiteEngine::EventType::KeyPressed)
	{
		LiteEngine::KeyPressedEvent& keyEvent = static_cast<LiteEngine::KeyPressedEvent&>(e);
        if (keyEvent.GetKeyCode() == LE_KEY_R){
            m_Ball.Position = {640.0f, 360.0f};
            initial = true;
            pressed = false;
            m_Ball.Velocity = {0,0};
            m_Player.Position={ 640.0f, 670.0f };
        }
        if (keyEvent.GetKeyCode()==LE_KEY_P){
            paused = !paused;
        }
	}
}

