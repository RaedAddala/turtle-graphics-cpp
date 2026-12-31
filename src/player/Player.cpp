#include "Painter.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <chrono>
#include <turtle/Player.hpp>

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

static bool savePicture(SDL_Surface* picture, const std::string& file)
{
	const bool saved = SDL_SavePNG(picture, file.c_str());
	SDL_Log("%s: %s", file.c_str(), saved ? "saved" : SDL_GetError());
	SDL_DestroySurface(picture);
	return saved;
}

int show(const Turtle& turtle, const std::string& title)
{
	return play(turtle, title, 0);
}

int play(const Turtle& turtle, const std::string& title, double seconds)
{
	using Clock = std::chrono::steady_clock;
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	const bool ready = openWindow(title, &window, &renderer);
	if (!ready) SDL_Log("%s", SDL_GetError());
	SDL_SetRenderVSync(renderer, 1);

	Painter painter(renderer, turtle);
	auto start = Clock::now();
	bool save = false;
	for (bool running = ready; running;)
	{
		const double elapsed = std::chrono::duration<double>(Clock::now() - start).count();
		const double done = elapsed < seconds ? elapsed / seconds : 1;
		if (save)
		{
			painter.paint(done, false);
			savePicture(SDL_RenderReadPixels(renderer, nullptr), title + ".png");
		}
		painter.paint(done, turtle.visible);
		SDL_RenderPresent(renderer);

		save = false;
		SDL_Event event;
		for (bool more = SDL_WaitEventTimeout(&event, done < 1 ? 0 : -1); more; more = SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT) running = false;
			if (event.type == SDL_EVENT_RENDER_TARGETS_RESET || event.type == SDL_EVENT_RENDER_DEVICE_RESET)
				painter.clear();
			constexpr SDL_Keymod modifiers = SDL_KMOD_CTRL | SDL_KMOD_SHIFT | SDL_KMOD_ALT | SDL_KMOD_GUI;
			if (event.type != SDL_EVENT_KEY_DOWN || event.key.repeat || (event.key.mod & modifiers)) continue;

			if (event.key.key == SDLK_ESCAPE)
				running = false;
			else if (event.key.key == SDLK_S)
				save = true;
			else
				start = Clock::now();
		}
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return !ready;
}

int save(const Turtle& turtle, const std::string& file, int width)
{
	if (width < 16 || width > 16384)
	{
		SDL_Log("%s: the width must be from 16 to 16384 pixels", file.c_str());
		return 1;
	}
	// Painted at twice the size and then scaled down, because SDL draws thin lines unevenly without a graphics card.
	const int height = width * viewHeight / viewWidth;
	SDL_Surface* large = SDL_CreateSurface(2 * width, 2 * height, SDL_PIXELFORMAT_XRGB8888);
	SDL_Renderer* renderer = SDL_CreateSoftwareRenderer(large);
	if (renderer) Painter(renderer, turtle).paint(1, false);
	SDL_RenderPresent(renderer);

	const bool saved = savePicture(SDL_ScaleSurface(large, width, height, SDL_SCALEMODE_LINEAR), file);
	SDL_DestroyRenderer(renderer);
	SDL_DestroySurface(large);
	return !saved;
}
}
