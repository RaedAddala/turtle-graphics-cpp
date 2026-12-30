#include "Window.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <string>

// The part of the drawing that always fits in the window, in turtle steps.
static constexpr int viewWidth = 1280, viewHeight = 720;

static bool openWindow(const char* title, SDL_Window** window, SDL_Renderer** renderer)
{
	if (!SDL_Init(SDL_INIT_VIDEO)) return false;
	const float zoom = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay()); // 1.5 if the system is set to 150%
	return SDL_CreateWindowAndRenderer(title, int(viewWidth * zoom), int(viewHeight * zoom),
	                                   SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY, window, renderer);
}

static void paint(SDL_Renderer* renderer, const Turtle& turtle, double progress)
{
	int width, height;
	SDL_GetRenderOutputSize(renderer, &width, &height);
	const double scale = std::min(double(width) / viewWidth, double(height) / viewHeight);
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);

	double left = progress * double(turtle.lines.size()); // in lines
	for (const Line& line : turtle.lines)
	{
		if (left <= 0) break;
		const Point to = line.from + std::min(left--, 1.0) * (line.to - line.from);
		const Point side = Point(0, line.width / 2) * (line.to - line.from) / std::abs(line.to - line.from);
		const SDL_FColor color{line.color.r / 255.0f, line.color.g / 255.0f, line.color.b / 255.0f, 1};
		const auto corner = [&](Point point)
		{
			point *= scale;
			const SDL_FPoint pixel{float(width / 2.0 + point.real()), float(height / 2.0 - point.imag())};
			return SDL_Vertex{pixel, color, {}};
		};
		const SDL_Vertex corners[] = {corner(line.from + side), corner(line.from - side), corner(to + side),
		                              corner(to - side)};
		const int triangles[] = {0, 1, 2, 1, 2, 3};
		SDL_RenderGeometry(renderer, nullptr, corners, 4, triangles, 6);
	}
}

static void savePicture(SDL_Renderer* renderer, const std::string& file)
{
	SDL_Surface* picture = SDL_RenderReadPixels(renderer, nullptr);
	const bool saved = SDL_SavePNG(picture, file.c_str());
	SDL_Log("%s: %s", file.c_str(), saved ? "saved" : SDL_GetError());
	SDL_DestroySurface(picture);
}

int show(const Turtle& turtle, const char* title, const Progress& progress)
{
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	const bool ready = openWindow(title, &window, &renderer);
	if (!ready) SDL_Log("%s", SDL_GetError());
	SDL_SetRenderVSync(renderer, 1);

	bool restart = true, save = false;
	for (bool running = ready; running;)
	{
		const double done = progress ? progress(restart) : 1;
		paint(renderer, turtle, done);
		if (save) savePicture(renderer, std::string(title) + ".png");
		SDL_RenderPresent(renderer); // waits for the screen's next refresh

		restart = save = false;
		SDL_Event event;
		for (bool more = SDL_WaitEventTimeout(&event, done < 1 ? 0 : -1); more; more = SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT) running = false;
			constexpr SDL_Keymod modifiers = SDL_KMOD_CTRL | SDL_KMOD_SHIFT | SDL_KMOD_ALT | SDL_KMOD_GUI;
			if (event.type != SDL_EVENT_KEY_DOWN || event.key.repeat || (event.key.mod & modifiers)) continue;

			if (event.key.key == SDLK_ESCAPE)
				running = false;
			else if (event.key.key == SDLK_S)
				save = true;
			else
				restart = true;
		}
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return !ready;
}
