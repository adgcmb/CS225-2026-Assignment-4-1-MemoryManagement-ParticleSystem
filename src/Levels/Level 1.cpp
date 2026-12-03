#include <AEEngine.h>
#include <imgui/imgui.h>
#include "Level 1.h"
#include "../Particle.hh"

static const int MAX_PARTICLES = 1000;
static const int PARTICLES_PER_FRAME = 15;

static Particle* particles[MAX_PARTICLES] = {};

int mode = 0;

bool ShowFrameworkMenu();

void Level_1_Load()
{

}

void Level_1_Init()
{

}

void Level_1_Update()
{
	// core keyboard shortcuts and GUI, do not delete this code!
	KeyboardInput();
	bool guiActive = ShowFrameworkMenu();

	float dt = ImGui::GetIO().DeltaTime;

	AEVec2 mouse = AEGetMouseData().position;

	// Update and delete particles
	for (int i = 0; i < MAX_PARTICLES; ++i)
	{
		if (particles[i] != nullptr)
		{
			particles[i]->Update(dt);

			if (particles[i]->IsDead())
			{
				delete particles[i];
				particles[i] = nullptr;
			}
		}
	}

	// Create new particles
	int created = 0;

	for (int i = 0; i < MAX_PARTICLES; ++i)
	{
		if (particles[i] == nullptr)
		{
			particles[i] = new Particle(mouse.x, mouse.y, AE_COLORS_YELLOW, 150.0f, 1.0f);

			created++;

			if (created == PARTICLES_PER_FRAME)
				break;
		}
	}

}

void Level_1_Render()
{
	// clear frame buffer, do not delete this code
	AEGfxSetClearColor(AEGfxColor(0, 0, 0));
	AEGfxClearBuffer();

	for (int i = 0; i < MAX_PARTICLES; ++i)
	{
		if (particles[i] != nullptr)
		{
			particles[i]->Draw();
		}
	}

}

void Level_1_Free()
{
	// Clean up particle system
	for (int i = 0; i < MAX_PARTICLES; ++i)
	{
		if (particles[i] != nullptr)
		{
			delete particles[i];
			particles[i] = nullptr;
		}
	}

}

void Level_1_Unload()
{

}

void KeyboardInput()
{
	if (AEInputKeyTriggered('R'))
		AESetGameStateNext(AE_GS_RESTART);
	if (AEInputKeyTriggered('Q') && AEInputKeyPressed(AE_KEY_CTRL))
		AESetGameStateNext(AE_GS_QUIT);
}

bool ShowFrameworkMenu()
{
	bool isGuiActive = false;
	mode = 0;

	// show File options 
	if (ImGui::BeginMainMenuBar())
	{
		if (ImGui::BeginMenu("Mode")) {

			if (ImGui::MenuItem("Restart", "1"))
				mode = 1;

			ImGui::EndMenu();
		}

		auto mSize = ImGui::GetWindowHeight();
		AEVec2 mouseVP = AEGetMouseData().position + AEVec2((float)AEGetSysWindowWidth() / 2.0f, (float)AEGetSysWindowHeight() / 2.0f);
		auto inMenu = mouseVP.y >= (AEGetSysWindowHeight() - mSize);
		isGuiActive = ImGui::IsAnyItemActive() || ImGui::IsAnyItemHovered() || inMenu;

		ImGui::EndMainMenuBar();
	}

	if (mode == 1) {
		AESetGameStateNext(AE_GS_RESTART);
	}

	return isGuiActive;
}

