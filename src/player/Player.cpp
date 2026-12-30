#include "Player.hpp"
#include "Window.hpp"
#include <chrono>

int play(const Turtle& turtle, const char* title, double seconds)
{
	using Clock = std::chrono::steady_clock;
	const auto progress = [seconds, start = Clock::now()](bool restart) mutable
	{
		if (restart) start = Clock::now();
		const double elapsed = std::chrono::duration<double>(Clock::now() - start).count();
		return elapsed < seconds ? elapsed / seconds : 1;
	};
	return show(turtle, title, progress);
}
