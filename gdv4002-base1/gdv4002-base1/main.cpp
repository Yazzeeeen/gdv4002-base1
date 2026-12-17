#include "Engine.h"
#include "Keys.h"
#include <bitset>

// Function prototypes
void myUpdate(GLFWwindow* window, double tDelta);
void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods);
// Global Variables
std::bitset <5> keys{ 0x0 };

int main(void) {

	// Initialise the engine (create window, setup OpenGL backend)
	int initResult = engineInit("GDV4002 - Applied Maths for Games", 1024, 1024);

	// If the engine initialisation failed report error and exit
	if (initResult != 0) {

		fprintf(stderr, "Cannot setup game window!!!\n");
		return initResult; // exit if setup failed
	}

	//
	// Setup game scene objects here
	//
	// Chapter 2 Adding Objects (Handbook)
	
	addObject(
		"player1",
		glm::vec2(-1.5f, 1.0f),
		glm::radians(45.0f),
		glm::vec2(0.5f, 0.5f),
		"Resources\\Textures\\player1_ship.png");
	
	addObject(
		"enemy",
		glm::vec2(0.0f, 0.0f), 
		0.0f, glm::vec2(0.75f, 0.75f), 
		"Resources\\Textures\\alien01.png");

	addObject(
		"enemy",
		glm::vec2(1.0f, 0.0f),
		0.0f, glm::vec2(0.75f, 0.75f),
		"Resources\\Textures\\alien01.png");
	
	addObject(
		"enemy",
		glm::vec2(2.0f, 0.0f),
		0.0f, glm::vec2(0.75f, 0.75f),
		"Resources\\Textures\\alien01.png");


	//
	// Set callback functions
	//
	setUpdateFunction(myUpdate);
	setKeyboardHandler(myKeyboardHandler);

	//list game object keys
	listGameObjectKeys();

	//list object counts
	listObjectCounts();

	// Enter main loop - this handles update and render calls
	engineMainLoop();

	// When we quit (close window for example), clean up engine resources
	engineShutdown();

	// return success :)
	return 0;
}

float enemyPhase[3] = { 6.0f, 3.0f, 2.0f };
float enemyPhaseVelocity[3] = { glm::radians(45.0f),
								glm::radians(37.0f),
								glm::radians(60.0f) };

void myUpdate(GLFWwindow*, double tDelta) {

	GameObjectCollection enemies = getObjectCollection("enemy");
	GameObject2D* objectToProcess = enemies.objectArray[0];

	for (int i = 0; i < enemies.objectCount; i++) {
		
		enemies.objectArray[i]->position.y = sinf(enemyPhase[i]);

		enemyPhase[i] += enemyPhaseVelocity[i] * tDelta;
	}

	static float playerSpeed = 1.0f;
	GameObject2D* player1 = getObject("player1");
	if (keys.test(Key::W) == true) {
		player1->position.y += playerSpeed * (float)tDelta;
	}
	if (keys.test(Key::S) == true) {
		player1->position.y -= playerSpeed * (float)tDelta;
	}
	if (keys.test(Key::A) == true) {
		player1->position.x -= playerSpeed * (float)tDelta;
	}
	if (keys.test(Key::D) == true) {
		player1->position.x += playerSpeed * (float)tDelta;
	}

	float player1RotationSpeed = glm::radians(90.0f);
	player1->orientation += player1RotationSpeed * tDelta;

	player1->orientation = player1->orientation + glm::radians(90.0) * tDelta;

	if (player1 != nullptr) {

		static float playerMass = 1.0f;
		static glm::vec2 playerVelocity = glm::vec2(0.0f, 0.0f);

		// Euler integration

		// 1) Sum forces
		glm::vec2 F = glm::vec2(0.0f, 0.0f);

		// 2) Calculate acceleration
		glm::vec2 a = F / playerMass;

		// 3) Calculate velocity
		playerVelocity = playerVelocity + a * (float)tDelta;

		// 4) Calculate position
		player1->position = player1->position + playerVelocity * (float)tDelta;
	}
}

void myKeyboardHandler(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (action == GLFW_PRESS) {

		switch (key)
		{
		case GLFW_KEY_ESCAPE:

			glfwSetWindowShouldClose(window, true);
			break;
		
		case GLFW_KEY_W:
			keys[Key::W] = true;
			break;
		
		case GLFW_KEY_S:
			keys[Key::S] = true;
			break;
		
		case GLFW_KEY_A:
			keys[Key::A] = true;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = true;
			break;
		}

		
		
	}
	else if (action == GLFW_RELEASE) {
		switch (key)
		{
		case GLFW_KEY_W:
			keys[Key::W] = false;
			break;

		case GLFW_KEY_S:
			keys[Key::S] = false;
			break;

		case GLFW_KEY_A:
			keys[Key::A] = false;
			break;

		case GLFW_KEY_D:
			keys[Key::D] = false;
			break;

		}
	}
}