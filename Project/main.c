
/*
 *   Source [main.c]
 */

#include "rose.h"

int main(void)
{
	ROSE_Init("My Window", 500, 500);
	
	while (ROSE_WindowIsOpen()) {
		ROSE_FrameClear(ROSE_COLOR_BLACK);
		ROSE_FrameRender();
	}
	
	ROSE_Quit();
}

