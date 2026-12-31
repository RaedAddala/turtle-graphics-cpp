#include "Painter.hpp"
#include <SDL3/SDL.h>
#include <chrono>
#include <turtle/Player.hpp>

namespace turtle
{
static bool openWindow(const std::string& title, SDL_Window** window, SDL_Renderer** renderer)
{
	if (!SDL_Init(SDL_INIT_VIDEO)) return false;
	const float zoom = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay()); // 1.5 if the system is set to 150%
	return SDL_CreateWindowAndRenderer(title.c_str(), int(viewWidth * zoom), int(viewHeight * zoom),
	                                   SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY, window, renderer);
}

static void savePicture(SDL_Renderer* renderer, const std::string& file)
{
	SDL_Surface* picture = SDL_RenderReadPixels(renderer, nullptr);
	const bool saved = SDL_SavePNG(picture, file.c_str());
	SDL_Log("%s: %s", file.c_str(), saved ? "saved" : SDL_GetError());
	SDL_DestroySurface(picture);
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
			savePicture(renderer, title + ".png");
		}
		painter.paint(done, turtle.visible);
		SDL_RenderPresent(renderer); // waits for the screen's next refresh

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
}
