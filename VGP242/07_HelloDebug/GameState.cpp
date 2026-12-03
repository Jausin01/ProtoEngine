#include "GameState.h"

using namespace ProtoEngine;
using namespace ProtoEngine::Input;
using namespace ProtoEngine::Graphics;


void GameState::Initialize()
{
	mCamera.SetPosition({ 0.0f, 1.0f, -3.0f });
	mCamera.SetLookAt({ 0.0f, 0.0f, 0.0f });

}

void GameState::Terminate()
{
	SimpleDraw::StaticTerminate();
}

void GameState::Update(float deltaTime)
{
	UpdateCamera(deltaTime);
}

void GameState::Render()
{
	SimpleDraw::Render(mCamera);
}

enum class Shape
{
	None,
	AABB,
	AABBFilled,
	Sphere,
	GroundPlane,
	GroundCircle,
	Transform
};

const char* gShapeNames[] =
{
	"None",
	"AABB",
	"AABBFilled",
	"Sphere",
	"GroundPlane",
	"GroundCircle",
	"Transform"
};

Shape gCurrentShape = Shape::None;

Color gShapeColor = Colors::White;

Math::Vector3 gAABBMin = { -2.0f, -2.0f, -2.0f };
Math::Vector3 gAABBMax = { 2.0f, 2.0f, 2.0f };

int gSphereSlices = 30;
int gSphereRings = 30;
float gSphereRadius = 1.0f;
Math::Vector3 gSphereOrigin = Math::Vector3::Zero;

float gGroundPlaneSize = 10.0f;

int gGroundCircleSlices = 30;
float gGroundCircleRadius = 1.0f;
Math::Vector3 gGroundCircleOrigin = Math::Vector3::Zero;

void GameState::DebugUI()
{
	ImGui::Begin("Debug", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
	

	ImGui::Separator();

	int currentShape = (int)gCurrentShape;
	if (ImGui::Combo("Shape", &currentShape, gShapeNames, std::size(gShapeNames)))
	{
		gCurrentShape = (Shape)currentShape;
	}

	if (gCurrentShape != Shape::None && gCurrentShape != Shape::Transform)
	{
		ImGui::ColorEdit4("Shape Color", &gShapeColor.r);
	}

	switch (gCurrentShape)
	{
	case Shape::None:
		break;
	case Shape::AABB:
	case Shape::AABBFilled:
		ImGui::DragFloat3("Min", &gAABBMin.x, 0.1f);
		ImGui::DragFloat3("Max", &gAABBMax.x, 0.1f);
		break;
	case Shape::Sphere:
		ImGui::DragInt("Slices", &gSphereSlices, 1.0f, 3, 100);
		ImGui::DragInt("Rings", &gSphereRings, 1.0f, 2, 100);
		ImGui::DragFloat("Radius", &gSphereRadius, 0.1f, 0.1f, 20.0f);
		ImGui::DragFloat3("Origin", &gSphereOrigin.x, 0.1f);
		break;
	case Shape::GroundPlane:
		ImGui::DragFloat("Size", &gGroundPlaneSize, 0.1f, 1.0f, 100.0f);
		break;
	case Shape::GroundCircle:
		ImGui::DragInt("Slices", &gGroundCircleSlices, 1.0f, 3, 100);
		ImGui::DragFloat("Radius", &gGroundCircleRadius, 0.1f, 0.1f, 20.0f);
		ImGui::DragFloat3("Origin", &gGroundCircleOrigin.x, 0.1f);
		break;
	case Shape::Transform:
		break;
	}
	ImGui::End();

	switch (gCurrentShape)
	{
	case Shape::None:
		break;
	case Shape::AABB:
		SimpleDraw::AddAABB(gAABBMin, gAABBMax, gShapeColor);
		break;
	case Shape::AABBFilled:
		SimpleDraw::AddFilledAABB(gAABBMin, gAABBMax, gShapeColor);
		break;
	case Shape::Sphere:
		SimpleDraw::AddSphere((uint32_t)gSphereSlices, (uint32_t)gSphereRings, gSphereRadius, gShapeColor, gSphereOrigin);
		break;
	case Shape::GroundPlane:
		SimpleDraw::AddGroundPlane(gGroundPlaneSize, gShapeColor);
		break;
	case Shape::GroundCircle:
		SimpleDraw::AddGroundCircle((uint32_t)gGroundCircleSlices, gGroundCircleRadius, gShapeColor, gGroundCircleOrigin);
		break;
	case Shape::Transform:
		SimpleDraw::AddTransform(Math::Matrix4::Identity);
		break;
	}

}

void GameState::UpdateCamera(float deltaTime)
{
	
	InputSystem* input = InputSystem::Get();
	const float moveSpeed = (input->IsKeyDown(KeyCode::LSHIFT)) ? 10.0f : 1.0f;
	const float turnSpeed = 1.0f;

	if (input->IsKeyDown(KeyCode::W))
	{
		mCamera.Walk(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::S))
	{
		mCamera.Walk(-moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::D))
	{
		mCamera.Strafe(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::A))
	{
		mCamera.Strafe(-moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::E))
	{
		mCamera.Rise(moveSpeed * deltaTime);
	}
	if (input->IsKeyDown(KeyCode::Q))
	{
		mCamera.Rise(-moveSpeed * deltaTime);
	}
	if (input->IsMouseDown(MouseButton::RBUTTON))
	{
		mCamera.Yaw(input->GetMouseMoveX() * turnSpeed * deltaTime);
		mCamera.Pitch(input->GetMouseMoveY() * turnSpeed * deltaTime);
	}
}