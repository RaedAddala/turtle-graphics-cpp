#include "Window.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <chrono>

namespace turtle
{
static bool openWindow(const std::string& title, SDL_Window** window, SDL_Renderer** renderer)
{
	if (!SDL_Init(SDL_INIT_VIDEO)) return false;
	const SDL_DisplayID display = SDL_GetPrimaryDisplay();
	SDL_Rect screen{0, 0, viewWidth, viewHeight};
	SDL_GetDisplayUsableBounds(display, &screen);
	// Leaves room for the title bar on small screens.
	const float zoom = std::min(
		{SDL_GetDisplayContentScale(display), 0.9f * float(screen.w) / viewWidth, 0.9f * float(screen.h) / viewHeight});
	return SDL_CreateWindowAndRenderer(title.c_str(), int(viewWidth * zoom), int(viewHeight * zoom),
	                                   SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY, window, renderer);
}

int run(const std::string& title, const Frame& frame)
{
	using Clock = std::chrono::steady_clock;
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	const bool ready = openWindow(title, &window, &renderer);
	if (!ready) SDL_Log("%s", SDL_GetError());
	SDL_SetRenderVSync(renderer, 1);

	Painter painter{renderer};
	auto start = Clock::now();
	for (bool running = ready; running;)
	{
		const double seconds = std::chrono::duration<double>(Clock::now() - start).count();
		const bool changes = frame(painter, seconds, true);
		SDL_RenderPresent(renderer);

		SDL_Event event;
		for (bool more = SDL_WaitEventTimeout(&event, changes ? 0 : -1); more; more = SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT) running = false;
			if (event.type == SDL_EVENT_RENDER_TARGETS_RESET || event.type == SDL_EVENT_RENDER_DEVICE_RESET)
				painter.clear();
			constexpr SDL_Keymod modifiers = SDL_KMOD_CTRL | SDL_KMOD_SHIFT | SDL_KMOD_ALT | SDL_KMOD_GUI;
			if (event.type != SDL_EVENT_KEY_DOWN || event.key.repeat || (event.key.mod & modifiers)) continue;

			if (event.key.key == SDLK_ESCAPE)
				running = false;
			else if (event.key.key == SDLK_S)
			{
				frame(painter, seconds, false);
				savePicture(SDL_RenderReadPixels(renderer, nullptr), title + ".png");
			}
			else
				start = Clock::now();
		}
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return !ready;
}

bool savePicture(SDL_Surface* picture, const std::string& file)
{
	const bool saved = SDL_SavePNG(picture, file.c_str());
	SDL_Log("%s: %s", file.c_str(), saved ? "saved" : SDL_GetError());
	SDL_DestroySurface(picture);
	return saved;
}
}
