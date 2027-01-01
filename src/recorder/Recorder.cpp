#include "../explorer/Scene.hpp"
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <cmath>
#include <turtle/Recorder.hpp>

namespace turtle
{
static int save(const Scene& scene, const std::string& file, double seconds, double zoom, int width)
{
	if (!validWidth(file, width)) return 1;
	const Camera paint = camera(scene, width);
	IMG_AnimationEncoder* encoder = IMG_CreateAnimationEncoder(file.c_str());
	const int last = int(std::min(1e5, std::max(1.0, 25 * seconds)));
	bool saved = encoder;
	for (int i = 0; saved && i <= last; ++i)
	{
		const double progress = double(i) / last, size = std::pow(zoom, -progress);
		SDL_Surface* picture = paint({size * scene.home.center, size * scene.home.size}, progress * seconds, true);
		saved = IMG_AddAnimationEncoderFrame(encoder, picture, i < last ? 40 : 2000);
		SDL_DestroySurface(picture);
	}
	if (encoder && !IMG_CloseAnimationEncoder(encoder)) saved = false;
	SDL_Log("%s: %s", file.c_str(), saved ? "saved" : SDL_GetError());
	return !saved;
}

int record(const Turtle& turtle, const std::string& file, double seconds, int width)
{
	return save(animate(turtle, seconds), file, seconds, 1, width);
}

int fly(const Turtle& turtle, const LSystem& system, const std::string& file, double seconds, double zoom, int width)
{
	const Scene scene = explorerScene(turtle, system);
	return save(scene, file, seconds, std::max(1.0, std::min(zoom, scene.mostZoom)), width);
}
}
