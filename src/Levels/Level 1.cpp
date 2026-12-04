#include <AEEngine.h>
#include <imgui/imgui.h>
#include "Level 1.h"
#include "../Particle.hh"

// Maximum number of active particles.
static const int MAX_PARTICLES = 1000;
// Maximum number of particles created each frame.
static const int PARTICLES_PER_FRAME = 15;

// Store particle pointers, initially all set to nullptr.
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
	KeyboardInput();
	bool guiActive = ShowFrameworkMenu();

	// Get the time elapsed since the previous frame.
	float dt = ImGui::GetIO().DeltaTime;

	// Get the mouse position to use as the particle spawn position.
	AEVec2 mouse = AEGetMouseData().position;

	// Update and delete particles
	for (int i = 0; i < MAX_PARTICLES; ++i)
	{
		if (particles[i] != nullptr)
		{
			// Update the position and lifetime of the active particle.
			particles[i]->Update(dt);

			// Remove expired particles and make their slots available.
			if (particles[i]->IsDead())
			{
				delete particles[i];
				particles[i] = nullptr;
			}
		}
	}

	// Create new particles
	// Count how many particles have been created this frame.
	int created = 0;

	for (int i = 0; i < MAX_PARTICLES; ++i)
	{
		// Find an empty slot for a new particle.
		if (particles[i] == nullptr)
		{
			// Spawn a yellow particle at the mouse with speed 150 and lifetime 1 second.
			particles[i] = new Particle(mouse.x, mouse.y, AE_COLORS_YELLOW, 150.0f, 1.0f);

			// Increase the number of particles created this frame.
			created++;

			// Stop spawning once the per-frame limit is reached.
			if (created == PARTICLES_PER_FRAME)
			{
				break;
			}
		}
	}

}

void Level_1_Render()
{
	AEGfxSetClearColor(AEGfxColor(0, 0, 0));
	AEGfxClearBuffer();

	for (int i = 0; i < MAX_PARTICLES; ++i)
	{
		if (particles[i] != nullptr)
		{
			// Draw the particle if its slot is occupied.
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

