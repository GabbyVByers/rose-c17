
/*
 *   Source [main.c]
 */

#include "rose.h"

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	ROSE_Init("My Window", 500, 500);
	
	while (ROSE_WindowIsOpen()) {
		ROSE_FrameClear(ROSE_COLOR_PURPLE);
		ROSE_FrameRender();
	}
	
	ROSE_Quit();
}

