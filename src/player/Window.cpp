#include "Window.hpp"
#define SDL_MAIN_HANDLED // the program keeps its own main
#include <SDL.h>
#include <algorithm>

static void paint(SDL_Renderer* renderer, const Turtle& turtle, double progress)
{
	int width, height;
	SDL_GetRendererOutputSize(renderer, &width, &height);
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);

	double left = progress * double(turtle.lines.size()); // in lines
	for (const Line& line : turtle.lines)
	{
		if (left <= 0) break;
		const Point to = line.from + std::min(left--, 1.0) * (line.to - line.from);
		const Point side = Point(0, line.width / 2) * (line.to - line.from) / std::abs(line.to - line.from);
		const auto corner = [&](Point point)
		{
			const SDL_FPoint pixel{float(width / 2.0 + point.real()), float(height / 2.0 - point.imag())};
			return SDL_Vertex{pixel, {line.color.r, line.color.g, line.color.b, 255}, {}};
		};
		const SDL_Vertex corners[] = {corner(line.from + side), corner(line.from - side), corner(to + side),
		                              corner(to - side)};
		const int triangles[] = {0, 1, 2, 1, 2, 3};
		SDL_RenderGeometry(renderer, nullptr, corners, 4, triangles, 6);
	}
	SDL_RenderPresent(renderer);
}

int show(const Turtle& turtle, const char* title, const Progress& progress)
{
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	SDL_SetMainReady();
	const bool failed = SDL_Init(SDL_INIT_VIDEO) < 0 ||
	                    SDL_CreateWindowAndRenderer(1280, 720, SDL_WINDOW_RESIZABLE, &window, &renderer) < 0;
	if (failed) SDL_Log("%s", SDL_GetError());

	SDL_SetWindowTitle(window, title);
	bool restart = true;
	for (bool open = !failed; open;)
	{
		const double done = progress ? progress(restart) : 1;
		paint(renderer, turtle, done);

		restart = false;
		SDL_Event event;
		for (int more = SDL_WaitEventTimeout(&event, done < 1 ? 16 : -1); more; more = SDL_PollEvent(&event))
		{
			restart |= event.type == SDL_KEYDOWN;
			if (event.type == SDL_QUIT || (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE))
				open = false;
		}
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return failed;
}
