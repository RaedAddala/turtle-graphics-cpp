#include "Scene.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <chrono>
#include <cmath>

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

/// The wheel and a double-click zoom at the mouse, and dragging moves the view.
static void look(View& view, const SDL_Event& event, const Painter& painter, const Scene& scene)
{
	const double pixel = std::max(view.size.real() / painter.width, view.size.imag() / painter.height);
	const auto zoom = [&](double x, double y, double factor)
	{
		const double largest = scene.home.size.real(), size = view.size.real();
		const double change = std::clamp(size / factor, largest / scene.mostZoom, largest) / size;
		view.center += (1 - change) * pixel * Point(x - painter.width / 2.0, painter.height / 2.0 - y);
		view.size *= change;
	};
	if (event.type == SDL_EVENT_MOUSE_WHEEL)
		zoom(event.wheel.mouse_x, event.wheel.mouse_y, std::pow(1.2, event.wheel.y));
	if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN && event.button.clicks == 2) zoom(event.button.x, event.button.y, 2);
	if (event.type == SDL_EVENT_MOUSE_MOTION && (event.motion.state & SDL_BUTTON_LMASK))
		view.center -= pixel * Point(event.motion.xrel, -event.motion.yrel);
}

int run(const std::string& title, const Scene& scene)
{
	using Clock = std::chrono::steady_clock;
	using namespace std::chrono_literals;
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
	const bool ready = openWindow(title, &window, &renderer);
	if (!ready) SDL_Log("%s", SDL_GetError());
	SDL_SetRenderVSync(renderer, 1);

	Painter painter{renderer};
	View view = scene.home;
	auto start = Clock::now(), moved = start;
	bool slow = false;
	for (bool running = ready; running;)
	{
		const auto now = Clock::now();
		const double seconds = std::chrono::duration<double>(now - start).count();
		const View shown = view;
		const bool stretched = slow && now - moved < 100ms && painter.stretch(view);
		const bool changes = stretched || scene.frame(painter, view, seconds, true);
		if (!stretched) slow = Clock::now() - now > 10ms;
		SDL_RenderPresent(renderer);

		SDL_Event event;
		for (bool more = SDL_WaitEventTimeout(&event, changes ? 0 : -1); more; more = SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT) running = false;
			if (event.type == SDL_EVENT_USER) start = Clock::now(), view = scene.home;
			if (event.type == SDL_EVENT_RENDER_TARGETS_RESET || event.type == SDL_EVENT_RENDER_DEVICE_RESET)
				painter.clear();

			SDL_ConvertEventToRenderCoordinates(renderer, &event);
			look(view, event, painter, scene);

			constexpr SDL_Keymod modifiers = SDL_KMOD_CTRL | SDL_KMOD_SHIFT | SDL_KMOD_ALT | SDL_KMOD_GUI;
			if (event.type != SDL_EVENT_KEY_DOWN || event.key.repeat || (event.key.mod & modifiers)) continue;

			if (event.key.key == SDLK_ESCAPE)
				running = false;
			else if (event.key.key == SDLK_S)
			{
				scene.frame(painter, view, seconds, false);
				savePicture(SDL_RenderReadPixels(renderer, nullptr), title + ".png");
			}
			else
				start = Clock::now(), view = scene.home;
		}
		if (view != shown) moved = Clock::now();
	}

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return !ready;
}
}
