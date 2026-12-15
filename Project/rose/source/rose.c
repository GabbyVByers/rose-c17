
/*
 *   Source [rose.c]
 */

#include "rose_internal.h"

/*
 *   API
 */

void ROSE_Init(const char* title, unsigned width, unsigned height)
{
	ROSE_CHECK_ALIVE(false);
	
	ROSE_ASSERT(title != NULL);
	ROSE_ASSERT(width != 0 && width <= INT_MAX);
	ROSE_ASSERT(height != 0 && height <= INT_MAX);
	
	#ifdef ROSE_DEBUG
	const bool debug_mode = true;
	#else
	const bool debug_mode = false;
	#endif
	
	const unsigned min = ROSE_MIN_SCREEN_WIDTH;
	width  = (width  < min) ? (min) : (width);
	height = (height < min) ? (min) : (height);
	
	SDL_CHECK(SDL_Init(SDL_INIT_VIDEO));
	SDL_CHECK(rose__window = SDL_CreateWindow(title, (int)width, (int)height, SDL_WINDOW_RESIZABLE));
	SDL_CHECK(SDL_SetWindowMinimumSize(rose__window, (int)min, (int)min));
	SDL_CHECK(rose__device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV, debug_mode, NULL));
	SDL_CHECK(SDL_ClaimWindowForGPUDevice(rose__device, rose__window));
	
	ROSE__PipelinesCreate();
	
	SDL_GPUSamplerCreateInfo sampler_info = {
		.min_filter     = SDL_GPU_FILTER_NEAREST,
		.mag_filter     = SDL_GPU_FILTER_NEAREST,
		.mipmap_mode    = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST,
		.address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
		.address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
		.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
	};
	
	SDL_CHECK(rose__nearest_sampler = SDL_CreateGPUSampler(rose__device, &sampler_info));
	
	sampler_info.min_filter = SDL_GPU_FILTER_LINEAR;
	sampler_info.mag_filter = SDL_GPU_FILTER_LINEAR;
	
	SDL_CHECK(rose__linear_sampler = SDL_CreateGPUSampler(rose__device, &sampler_info));
	
	const uint32_t white = 0xFFFFFFFF;
	rose__white_texture = ROSE__TextureCreate(&white, 1, 1);
	
	static const ROSE_Vertex2D quad[ROSE_VERTICES_PER_QUAD] = {
		{ .position = { 0.0f, 0.0f }, .texcoords = { 0.0f, 0.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f } },
		{ .position = { 1.0f, 0.0f }, .texcoords = { 1.0f, 0.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f } },
		{ .position = { 1.0f, 1.0f }, .texcoords = { 1.0f, 1.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f } },
		{ .position = { 0.0f, 0.0f }, .texcoords = { 0.0f, 0.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f } },
		{ .position = { 1.0f, 1.0f }, .texcoords = { 1.0f, 1.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f } },
		{ .position = { 0.0f, 1.0f }, .texcoords = { 0.0f, 1.0f }, .color = { 1.0f, 1.0f, 1.0f, 1.0f } },
	};
	
	rose__quad_buffer = ROSE__VertexBufferCreate(ROSE_VERTICES_PER_QUAD);
	ROSE__VertexBufferUpload(rose__quad_buffer, quad, ROSE_VERTICES_PER_QUAD);
	
	rose__start_ticks = SDL_GetTicksNS();
	rose__frame_ticks = rose__start_ticks;
	rose__fps_ticks = rose__start_ticks;
	
	rose__alive = true;
}

void ROSE_Quit(void)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_CHECK_FRAME(false);
	
	ROSE_ASSERT(rose__texture_count == 0);
	ROSE_ASSERT(rose__shape_count == 0);
	ROSE_ASSERT(rose__sprite_count == 0);
	ROSE_ASSERT(rose__font_count == 0);
	ROSE_ASSERT(rose__text_count == 0);
	
	SDL_CHECK(SDL_WaitForGPUIdle(rose__device));
	SDL_ReleaseGPUTransferBuffer(rose__device, rose__upload_buffer);
	SDL_ReleaseGPUBuffer(rose__device, rose__quad_buffer);
	SDL_ReleaseGPUTexture(rose__device, rose__white_texture);
	SDL_ReleaseGPUSampler(rose__device, rose__nearest_sampler);
	SDL_ReleaseGPUSampler(rose__device, rose__linear_sampler);
	
	for (unsigned i = 0; i < ROSE_PRIMITIVE_COUNT; i++) {
		SDL_ReleaseGPUGraphicsPipeline(rose__device, rose__pipelines[i]);
		rose__pipelines[i] = NULL;
	}
	
	SDL_ReleaseWindowFromGPUDevice(rose__device, rose__window);
	SDL_DestroyGPUDevice(rose__device);
	SDL_DestroyWindow(rose__window);
	SDL_Quit();
	
	rose__window = NULL;
	rose__device = NULL;
	rose__command_buffer = NULL;
	rose__swapchain_texture = NULL;
	rose__swapchain_width = 0;
	rose__swapchain_height = 0;
	rose__render_pass = NULL;
	rose__bound_pipeline = NULL;
	rose__nearest_sampler = NULL;
	rose__linear_sampler = NULL;
	rose__white_texture = NULL;
	rose__quad_buffer = NULL;
	rose__upload_buffer = NULL;
	rose__upload_capacity = 0;
	rose__minimized = false;
	
	memset(rose__key_pressed, 0, sizeof(rose__key_pressed));
	memset(rose__key_released, 0, sizeof(rose__key_released));
	memset(rose__mouse_pressed, 0, sizeof(rose__mouse_pressed));
	memset(rose__mouse_released, 0, sizeof(rose__mouse_released));
	rose__mouse_scroll = 0.0f;
	rose__mouse_velocity = ROSE_VEC2_ZERO;
	
	rose__start_ticks = 0;
	rose__frame_ticks = 0;
	rose__frame_delta = 0.0f;
	rose__fps_ticks = 0;
	rose__fps_frames = 0;
	rose__fps = 0.0f;
	
	rose__alive = false;
}

void ROSE_WindowVSync(bool vsync)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_CHECK_FRAME(false);
	
	SDL_GPUPresentMode mode = SDL_GPU_PRESENTMODE_VSYNC;
	
	if (!vsync) {
		if (SDL_WindowSupportsGPUPresentMode(rose__device, rose__window, SDL_GPU_PRESENTMODE_IMMEDIATE)) {
			mode = SDL_GPU_PRESENTMODE_IMMEDIATE;
		} else if (SDL_WindowSupportsGPUPresentMode(rose__device, rose__window, SDL_GPU_PRESENTMODE_MAILBOX)) {
			mode = SDL_GPU_PRESENTMODE_MAILBOX;
		}
	}
	
	SDL_CHECK(SDL_SetGPUSwapchainParameters(rose__device, rose__window, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, mode));
}

bool ROSE_WindowMinimized(void)
{
	ROSE_CHECK_ALIVE(true);
	return rose__minimized;
}

bool ROSE_WindowIsOpen(void)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_CHECK_FRAME(false);
	
	const uint64_t ticks = SDL_GetTicksNS();
	rose__frame_delta = (float)((double)(ticks - rose__frame_ticks) / (double)SDL_NS_PER_SECOND);
	rose__frame_ticks = ticks;
	rose__fps_frames++;
	
	if (ticks - rose__fps_ticks >= ROSE_FPS_INTERVAL_NS) {
		rose__fps = (float)((double)rose__fps_frames * (double)SDL_NS_PER_SECOND / (double)(ticks - rose__fps_ticks));
		rose__fps_ticks = ticks;
		rose__fps_frames = 0;
	}
	
	memset(rose__key_pressed, 0, sizeof(rose__key_pressed));
	memset(rose__key_released, 0, sizeof(rose__key_released));
	memset(rose__mouse_pressed, 0, sizeof(rose__mouse_pressed));
	memset(rose__mouse_released, 0, sizeof(rose__mouse_released));
	rose__mouse_scroll = 0.0f;
	rose__mouse_velocity = ROSE_VEC2_ZERO;
	
	bool open = true;
	SDL_Event event;
	
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case (SDL_EVENT_QUIT):
			case (SDL_EVENT_WINDOW_CLOSE_REQUESTED): {
				open = false;
				break;
			}
			case SDL_EVENT_KEY_DOWN: {
				if (!event.key.repeat && event.key.scancode < SDL_SCANCODE_COUNT) {
					rose__key_pressed[event.key.scancode] = true;
				} break;
			}
			case SDL_EVENT_KEY_UP: {
				if (event.key.scancode < SDL_SCANCODE_COUNT) {
					rose__key_released[event.key.scancode] = true;
				} break;
			}
			case SDL_EVENT_MOUSE_BUTTON_DOWN: {
				if (event.button.button < ROSE_MOUSE_BUTTON_COUNT) {
					rose__mouse_pressed[event.button.button] = true;
				} break;
			}
			case SDL_EVENT_MOUSE_BUTTON_UP: {
				if (event.button.button < ROSE_MOUSE_BUTTON_COUNT) {
					rose__mouse_released[event.button.button] = true;
				} break;
			}
			case SDL_EVENT_MOUSE_WHEEL: {
				const float direction = (event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED) ? (-1.0f) : (1.0f);
				rose__mouse_scroll += event.wheel.y * direction;
				break;
			}
			case SDL_EVENT_MOUSE_MOTION: {
				rose__mouse_velocity.x += event.motion.xrel;
				rose__mouse_velocity.y += event.motion.yrel;
				break;
			}
			default: break;
		}
	}
	
	rose__minimized = (SDL_GetWindowFlags(rose__window) & SDL_WINDOW_MINIMIZED) != 0;
	
	return open;
}

float ROSE_WindowFPS(void)
{
	ROSE_CHECK_ALIVE(true);
	return rose__fps;
}

float ROSE_FrameDelta(void)
{
	ROSE_CHECK_ALIVE(true);
	return rose__frame_delta;
}

double ROSE_Time(void)
{
	ROSE_CHECK_ALIVE(true);
	return (double)(SDL_GetTicksNS() - rose__start_ticks) / (double)SDL_NS_PER_SECOND;
}

void ROSE_FrameClear(ROSE_Color color)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_CHECK_FRAME(false);
	
	if (rose__minimized) {
		SDL_Delay(10);
	}
	
	SDL_CHECK(rose__command_buffer = SDL_AcquireGPUCommandBuffer(rose__device));
	SDL_CHECK(SDL_WaitAndAcquireGPUSwapchainTexture(rose__command_buffer, rose__window, &rose__swapchain_texture, &rose__swapchain_width, &rose__swapchain_height));
	
	if (rose__swapchain_texture != NULL) {
		const SDL_GPUColorTargetInfo target = {
			.texture = rose__swapchain_texture,
			.clear_color = {
				.r = color.r,
				.g = color.g,
				.b = color.b,
				.a = color.a
			},
			.load_op  = SDL_GPU_LOADOP_CLEAR,
			.store_op = SDL_GPU_STOREOP_STORE,
		};
		
		SDL_CHECK(rose__render_pass = SDL_BeginGPURenderPass(rose__command_buffer, &target, 1, NULL));
	}
	
	rose__frame = true;
}

void ROSE_FrameRender(void)
{
	ROSE_CHECK_ALIVE(true);
	ROSE_CHECK_FRAME(true);
	
	if (rose__render_pass != NULL) {
		SDL_EndGPURenderPass(rose__render_pass);
		rose__render_pass = NULL;
		rose__bound_pipeline = NULL;
	}
	
	SDL_CHECK(SDL_SubmitGPUCommandBuffer(rose__command_buffer));
	rose__command_buffer = NULL;
	rose__swapchain_texture = NULL;
	
	rose__frame = false;
}

