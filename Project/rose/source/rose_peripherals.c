
/*
 *   Source [rose_peripherals.c]
 */

#include "rose_internal.h"

bool ROSE_MousePressing(ROSE_MouseButton button)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_ASSERT(button >= ROSE_MOUSE_LEFT && button <= ROSE_MOUSE_X2);
	
	return (SDL_GetMouseState(NULL, NULL) & SDL_BUTTON_MASK(button)) != 0;
}

bool ROSE_MousePressed(ROSE_MouseButton button)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_ASSERT(button >= ROSE_MOUSE_LEFT && button <= ROSE_MOUSE_X2);
	
	return rose__mouse_pressed[button];
}

bool ROSE_MouseReleased(ROSE_MouseButton button)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_ASSERT(button >= ROSE_MOUSE_LEFT && button <= ROSE_MOUSE_X2);
	
	return rose__mouse_released[button];
}

float ROSE_MouseScroll(void)
{
	ROSE_CHECK_ALIVE(true);
	
	return rose__mouse_scroll;
}

ROSE_Vec2 ROSE_MousePosition(void)
{
	ROSE_CHECK_ALIVE(true);
	
	float xpos = 0.0f;
	float ypos = 0.0f;
	SDL_GetMouseState(&xpos, &ypos);
	
	return (ROSE_Vec2) {
		.x = xpos,
		.y = ypos,
	};
}

ROSE_Vec2 ROSE_MouseVelocity(void)
{
	ROSE_CHECK_ALIVE(true);
	
	return rose__mouse_velocity;
}

void ROSE_MouseCursorHide(void)
{
	ROSE_CHECK_ALIVE(true);
	
	SDL_CHECK(SDL_HideCursor());
}

void ROSE_MouseCursorReveal(void)
{
	ROSE_CHECK_ALIVE(true);
	
	SDL_CHECK(SDL_ShowCursor());
}

bool ROSE_KeyboardPressing(ROSE_Scancode scancode)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_ASSERT((unsigned)scancode < SDL_SCANCODE_COUNT);
	
	return SDL_GetKeyboardState(NULL)[scancode];
}

bool ROSE_KeyboardPressed(ROSE_Scancode scancode)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_ASSERT((unsigned)scancode < SDL_SCANCODE_COUNT);
	
	return rose__key_pressed[scancode];
}

bool ROSE_KeyboardReleased(ROSE_Scancode scancode)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_ASSERT((unsigned)scancode < SDL_SCANCODE_COUNT);
	
	return rose__key_released[scancode];
}

