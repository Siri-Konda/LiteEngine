#pragma once
#include "LiteEngine.h"
#include "GameObject.h"

#include <vector>

class GameLayer : public LiteEngine::Layer
{
public:
	GameLayer();

	void OnAttach() override;
	void OnUpdate(LiteEngine::Timestep ts) override;
	void OnEvent(LiteEngine::Event& e) override;

private:
	LiteEngine::OrthographicCamera m_Camera;
	std::vector<GameObject> m_Objects;
	GameObject m_Player;
	GameObject m_Ball;
};

enum Direction {
	UP,
	RIGHT,
	DOWN,
	LEFT
};    

typedef std::tuple<bool, Direction, glm::vec2> Collision;
/*
	Tasks :
	1) Use onattach() onevent() and onupdate() funtions for respective works.
		{
			onattach -> for loading textures and gameobjects

			onupdate -> everything happening every frame including polling based events (Look over interrupt and polling OS concepts on high level)
			(basically onupdate asks glfw "did this event occur or not on this frame", wheras onevent is like "tell me when this event happened ill 
			not ask you")
			
			onevent -> any event you discretly want to monitor happening (pause and reset buttons for later tasks)
		}
	2) Create a player sqaure and two fixed squares, handle screen clamping and collision amongst them. Player should move with WASD.
	3) Create a ball(still a sqaure as we have drawquad() api only yet, but use a circle png with transparent areas to make it look circle.
		(We have ball.png in Sandbox/assests/textures)) -> intructions for using textures are given
		You can use ai help to good extent to do the following but think properly beforehand :
		-> This ball should start somewhere at rest and should shoot out in any direction you drag and release your mouse to. Its velocity
			should slowly decrease untill its at rest
		-> This will collide with screen borders and all other fixed objects and player squares but this time it should collide as a circle not a square.
		-> Even though velocity is decreasing continuosly, but after every collision it should jump reduce by some factor to represent some 
			form of damping. Try different varitions as you like here
	4) Use onevent to have two more funtionalities with R and P, R to reset everything to intial position ready to shoot, P to pause everything.

	Use this chapter for reference(collision): https://learnopengl.com/In-Practice/2D-Game/Collisions/Collision-detection
		: https://learnopengl.com/In-Practice/2D-Game/Collisions/Collision-resolution
	(This chapter has different object origin from that what we use, so dont copy paste)
*/