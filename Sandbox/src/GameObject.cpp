#include "hzpch.h"
#include "GameObject.h"

GameObject::GameObject(glm::vec2 pos, glm::vec2 size, glm::vec4 color,
	LiteEngine::Ref<LiteEngine::Texture2D> sprite)
	: Position(pos), Size(size), Color(color), Sprite(sprite)
{
}

void GameObject::Update(float dt)
{
	Position += Velocity * dt;
}

void GameObject::Draw()
{
	if (!Active)
		return;

	if (Sprite)
		LiteEngine::Renderer2D::DrawQuad(Position, Size, Sprite);
	else
		LiteEngine::Renderer2D::DrawQuad(Position, Size, Color);
}