#include "hzpch.h"
#include "GameLayer.h"

#include "LiteEngine/Events/KeyEvent.h"
#include "LiteEngine/Events/MouseEvent.h"

#include <cmath>

namespace
{
	constexpr float ScreenWidth = 1280.0f;
	constexpr float ScreenHeight = 720.0f;
	constexpr float CollisionDamping = 0.78f;

	bool Overlaps(const glm::vec2& firstPosition, const glm::vec2& firstSize,
		const glm::vec2& secondPosition, const glm::vec2& secondSize)
	{
		const glm::vec2 halfFirst = firstSize * 0.5f;
		const glm::vec2 halfSecond = secondSize * 0.5f;
		return std::abs(firstPosition.x - secondPosition.x) < halfFirst.x + halfSecond.x
			&& std::abs(firstPosition.y - secondPosition.y) < halfFirst.y + halfSecond.y;
	}

	bool ResolveCircleAgainstBox(glm::vec2& circlePosition, glm::vec2& circleVelocity,
		float radius, const glm::vec2& boxPosition, const glm::vec2& boxSize)
	{
		const glm::vec2 halfBox = boxSize * 0.5f;
		const glm::vec2 minimum = boxPosition - halfBox;
		const glm::vec2 maximum = boxPosition + halfBox;
		const glm::vec2 closest(
			std::clamp(circlePosition.x, minimum.x, maximum.x),
			std::clamp(circlePosition.y, minimum.y, maximum.y));
		const glm::vec2 difference = circlePosition - closest;
		const float distanceSquared = glm::dot(difference, difference);
		if (distanceSquared >= radius * radius)
			return false;

		glm::vec2 normal;
		float penetration;
		if (distanceSquared > 0.000001f)
		{
			const float distance = std::sqrt(distanceSquared);
			normal = difference / distance;
			penetration = radius - distance;
		}
		else
		{
			const float toLeft = circlePosition.x - minimum.x;
			const float toRight = maximum.x - circlePosition.x;
			const float toTop = circlePosition.y - minimum.y;
			const float toBottom = maximum.y - circlePosition.y;
			const float nearestSide = std::min({ toLeft, toRight, toTop, toBottom });

			if (nearestSide == toLeft)
				normal = { -1.0f, 0.0f };
			else if (nearestSide == toRight)
				normal = { 1.0f, 0.0f };
			else if (nearestSide == toTop)
				normal = { 0.0f, -1.0f };
			else
				normal = { 0.0f, 1.0f };

			penetration = radius + nearestSide;
		}

		circlePosition += normal * (penetration + 0.01f);
		const float velocityAlongNormal = glm::dot(circleVelocity, normal);
		if (velocityAlongNormal < 0.0f)
		{
			circleVelocity -= (1.0f + CollisionDamping) * velocityAlongNormal * normal;
			circleVelocity *= CollisionDamping;
		}
		return true;
	}
}

GameLayer::GameLayer()
	: Layer("GameLayer"), m_Camera(0.0f, ScreenWidth, ScreenHeight, 0.0f)
{
}

void GameLayer::OnAttach()
{
	const auto ballTexture = LiteEngine::Texture2D::Create("assets/textures/ball.png");
	m_Player = GameObject({ 640.0f, 360.0f }, { 72.0f, 72.0f }, { 0.2f, 0.8f, 1.0f, 1.0f });
	m_Objects.emplace_back(glm::vec2(400.0f, 200.0f), glm::vec2(100.0f, 100.0f),
		glm::vec4(0.3f, 0.9f, 0.4f, 1.0f));
	m_Objects.emplace_back(glm::vec2(900.0f, 440.0f), glm::vec2(100.0f, 100.0f),
		glm::vec4(1.0f, 0.65f, 0.25f, 1.0f));
	m_Ball = GameObject({ 640.0f, 600.0f }, { 48.0f, 48.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, ballTexture);
}

void GameLayer::Reset()
{
	m_Player.Position = { 640.0f, 360.0f };
	m_Player.Velocity = { 0.0f, 0.0f };
	m_Ball.Position = { 640.0f, 600.0f };
	m_Ball.Velocity = { 0.0f, 0.0f };
	m_Paused = false;
	m_IsDragging = false;
}

void GameLayer::MovePlayer(const glm::vec2& movement)
{
	const glm::vec2 halfSize = m_Player.Size * 0.5f;
	for (int axis = 0; axis < 2; ++axis)
	{
		glm::vec2 candidate = m_Player.Position;
		candidate[axis] += movement[axis];
		candidate.x = std::clamp(candidate.x, halfSize.x, ScreenWidth - halfSize.x);
		candidate.y = std::clamp(candidate.y, halfSize.y, ScreenHeight - halfSize.y);

		bool blocked = false;
		for (const auto& object : m_Objects)
		{
			if (Overlaps(candidate, m_Player.Size, object.Position, object.Size))
			{
				blocked = true;
				break;
			}
		}
		if (!blocked)
			m_Player.Position = candidate;
	}
}

void GameLayer::UpdateBall(float dt)
{
	const float radius = m_Ball.Size.x * 0.5f;
	const int steps = std::max(1, static_cast<int>(std::ceil(dt * 120.0f)));
	const float stepDt = dt / static_cast<float>(steps);

	for (int step = 0; step < steps; ++step)
	{
		m_Ball.Position += m_Ball.Velocity * stepDt;

		if (m_Ball.Position.x < radius)
		{
			m_Ball.Position.x = radius;
			if (m_Ball.Velocity.x < 0.0f)
			{
				m_Ball.Velocity.x = -m_Ball.Velocity.x * CollisionDamping;
				m_Ball.Velocity.y *= CollisionDamping;
			}
		}
		else if (m_Ball.Position.x > ScreenWidth - radius)
		{
			m_Ball.Position.x = ScreenWidth - radius;
			if (m_Ball.Velocity.x > 0.0f)
			{
				m_Ball.Velocity.x = -m_Ball.Velocity.x * CollisionDamping;
				m_Ball.Velocity.y *= CollisionDamping;
			}
		}
		if (m_Ball.Position.y < radius)
		{
			m_Ball.Position.y = radius;
			if (m_Ball.Velocity.y < 0.0f)
			{
				m_Ball.Velocity.y = -m_Ball.Velocity.y * CollisionDamping;
				m_Ball.Velocity.x *= CollisionDamping;
			}
		}
		else if (m_Ball.Position.y > ScreenHeight - radius)
		{
			m_Ball.Position.y = ScreenHeight - radius;
			if (m_Ball.Velocity.y > 0.0f)
			{
				m_Ball.Velocity.y = -m_Ball.Velocity.y * CollisionDamping;
				m_Ball.Velocity.x *= CollisionDamping;
			}
		}

		for (const auto& object : m_Objects)
			ResolveCircleAgainstBox(m_Ball.Position, m_Ball.Velocity, radius, object.Position, object.Size);
		ResolveCircleAgainstBox(m_Ball.Position, m_Ball.Velocity, radius, m_Player.Position, m_Player.Size);

		m_Ball.Velocity *= std::exp(-0.25f * stepDt);
		if (glm::dot(m_Ball.Velocity, m_Ball.Velocity) < 36.0f)
			m_Ball.Velocity = { 0.0f, 0.0f };
	}
}

void GameLayer::OnUpdate(LiteEngine::Timestep ts)
{
	const float dt = std::min(static_cast<float>(ts), 0.05f);
	if (!m_Paused)
	{
		glm::vec2 movement(0.0f);
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_A)) movement.x -= 1.0f;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_D)) movement.x += 1.0f;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_W)) movement.y -= 1.0f;
		if (LiteEngine::Input::IsKeyPressed(LE_KEY_S)) movement.y += 1.0f;
		const float movementLength = glm::length(movement);
		if (movementLength > 0.0f)
			MovePlayer(movement * (320.0f * dt / movementLength));

		UpdateBall(dt);
	}

	LiteEngine::RenderCommand::SetClearColor({ 0.1f, 0.1f, 0.12f, 1.0f });
	LiteEngine::RenderCommand::Clear();
	LiteEngine::Renderer2D::BeginScene(m_Camera);
	for (auto& object : m_Objects)
		object.Draw();
	m_Player.Draw();
	m_Ball.Draw();
	LiteEngine::Renderer2D::EndScene();
}

void GameLayer::OnEvent(LiteEngine::Event& e)
{
	if (e.GetEventType() == LiteEngine::EventType::KeyPressed)
	{
		auto& keyEvent = static_cast<LiteEngine::KeyPressedEvent&>(e);
		if (keyEvent.GetRepeatCount() == 0)
		{
			if (keyEvent.GetKeyCode() == LE_KEY_R)
				Reset();
			else if (keyEvent.GetKeyCode() == LE_KEY_P)
				m_Paused = !m_Paused;
		}
	}
	else if (e.GetEventType() == LiteEngine::EventType::MouseButtonPressed)
	{
		auto& mouseEvent = static_cast<LiteEngine::MouseButtonPressedEvent&>(e);
		if (!m_Paused && mouseEvent.GetMouseButton() == LE_MOUSE_BUTTON_LEFT
			&& glm::dot(m_Ball.Velocity, m_Ball.Velocity) == 0.0f)
		{
			const auto [mouseX, mouseY] = LiteEngine::Input::GetMousePosition();
			const glm::vec2 mousePosition(mouseX, mouseY);
			const float grabRadius = m_Ball.Size.x * 0.5f + 20.0f;
			if (glm::dot(mousePosition - m_Ball.Position, mousePosition - m_Ball.Position)
				<= grabRadius * grabRadius)
			{
				m_DragStart = mousePosition;
				m_IsDragging = true;
			}
		}
	}
	else if (e.GetEventType() == LiteEngine::EventType::MouseButtonReleased)
	{
		auto& mouseEvent = static_cast<LiteEngine::MouseButtonReleasedEvent&>(e);
		if (mouseEvent.GetMouseButton() == LE_MOUSE_BUTTON_LEFT && m_IsDragging)
		{
			const auto [mouseX, mouseY] = LiteEngine::Input::GetMousePosition();
			glm::vec2 launchVelocity(mouseX - m_DragStart.x, mouseY - m_DragStart.y);
			const float dragLength = glm::length(launchVelocity);
			if (!m_Paused && dragLength >= 12.0f)
			{
				const float launchSpeed = std::min(dragLength * 4.0f, 900.0f);
				m_Ball.Velocity = launchVelocity * (launchSpeed / dragLength);
			}
			m_IsDragging = false;
		}
	}
}
