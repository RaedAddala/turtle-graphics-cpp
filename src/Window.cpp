#include "Window.hpp"
#define SDL_MAIN_HANDLED // the program keeps its own main
#include <SDL.h>

static void paint(SDL_Renderer* renderer, const Turtle& turtle)
{
	int width, height;
	SDL_GetRendererOutputSize(renderer, &width, &height);
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderClear(renderer);

	for (const Line& line : turtle.lines)
	{
		const Point side = Point(0, line.width / 2) * (line.to - line.from) / std::abs(line.to - line.from);
		const auto corner = [&](Point point)
		{
			const SDL_FPoint pixel{float(width / 2.0 + point.real()), float(height / 2.0 - point.imag())};
			return SDL_Vertex{pixel, {line.color.r, line.color.g, line.color.b, 255}, {}};
		};
		const SDL_Vertex corners[] = {corner(line.from + side), corner(line.from - side), corner(line.to + side),
		                              corner(line.to - side)};
		const int triangles[] = {0, 1, 2, 1, 2, 3};
		SDL_RenderGeometry(renderer, nullptr, corners, 4, triangles, 6);
	}
	SDL_RenderPresent(renderer);
}

int show(const Turtle& turtle, const char* title)
{
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	SDL_SetMainReady();
	const bool failed = SDL_Init(SDL_INIT_VIDEO) < 0 ||
	                    SDL_CreateWindowAndRenderer(1280, 720, SDL_WINDOW_RESIZABLE, &window, &renderer) < 0;
	if (failed) SDL_Log("%s", SDL_GetError());

	SDL_SetWindowTitle(window, title);
	SDL_Event event;
	while (!failed && SDL_WaitEvent(&event) && event.type != SDL_QUIT)
		if (event.type == SDL_WINDOWEVENT) paint(renderer, turtle);

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return failed;
}
