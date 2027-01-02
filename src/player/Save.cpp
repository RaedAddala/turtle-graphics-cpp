#include "Scene.hpp"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <locale>
#include <memory>
#include <sstream>
#include <msf_gif.h>
#include <turtle/Player.hpp>

namespace turtle
{
static bool validWidth(const std::string& file, int width)
{
	if (width >= 16 && width <= 16384) return true;
	SDL_Log("%s: the width must be from 16 to 16384 pixels", file.c_str());
	return false;
}

static bool report(const std::string& file, bool saved)
{
	SDL_Log("%s: %s", file.c_str(), saved ? "saved" : SDL_GetError());
	return saved;
}

bool savePicture(SDL_Surface* picture, const std::string& file)
{
	const bool saved = SDL_SavePNG(picture, file.c_str());
	SDL_DestroySurface(picture);
	return report(file, saved);
}

/// Paints pictures of a scene without a window. The caller frees them.
static auto camera(const Scene& scene, int width)
{
	// Painted at twice the size and then scaled down, because SDL draws thin lines unevenly without a graphics card.
	const int height = width * viewHeight / viewWidth;
	SDL_Surface* large = SDL_CreateSurface(2 * width, 2 * height, SDL_PIXELFORMAT_XRGB8888);
	const auto destroy = [large](SDL_Renderer* renderer)
	{
		SDL_DestroyRenderer(renderer);
		SDL_DestroySurface(large);
	};
	const std::shared_ptr<SDL_Renderer> renderer(SDL_CreateSoftwareRenderer(large), destroy);

	return [=, painter = Painter{renderer.get()}](const View& view, double seconds, bool withTurtle) mutable
	{
		if (renderer) scene.frame(painter, view, seconds, withTurtle);
		SDL_RenderPresent(renderer.get());
		return SDL_ScaleSurface(large, width, height, SDL_SCALEMODE_LINEAR);
	};
}

static std::ostream& operator<<(std::ostream& out, Color color)
{
	return out << "rgb(" << int(color.r) << ',' << int(color.g) << ',' << int(color.b) << ')';
}

static bool saveSvg(const Turtle& turtle, const std::string& file, int width)
{
	const View view = fit(turtle);
	const double zoom = std::max(view.size.real() / viewWidth, view.size.imag() / viewHeight);
	const Point size = zoom * Point(viewWidth, viewHeight), corner = view.center - std::conj(size) / 2.0;

	std::ostringstream svg;
	svg.imbue(std::locale::classic());
	svg << "<svg xmlns='http://www.w3.org/2000/svg' width='" << width << "' viewBox='0 0 " << size.real() << ' '
		<< size.imag() << "' fill='none' stroke-linecap='round' stroke-linejoin='round'>\n<path fill='"
		<< turtle.background << "' d='M0 0H" << size.real() << 'V' << size.imag() << "H0";

	const auto write = [&](char command, Point point)
	{ svg << command << point.real() - corner.real() << ' ' << corner.imag() - point.imag(); };
	Line last{};
	for (const Line& line : turtle.lines)
	{
		if (!line.penDown || !(line.width > 0) || !std::isfinite(std::abs(line.from) + std::abs(line.to))) continue;
		const bool same = line.color == last.color && line.width == last.width;
		if (!same) svg << "'/>\n<path stroke='" << line.color << "' stroke-width='" << line.width << "' d='";
		if (!same || line.from != last.to) write('M', line.from);
		write('L', line.to);
		last = line;
	}
	svg << "'/>\n</svg>\n";
	const std::string text = svg.str();
	return report(file, SDL_SaveFile(file.c_str(), text.data(), text.size()));
}

int save(const Turtle& turtle, const std::string& file, int width)
{
	if (!validWidth(file, width)) return 1;
	if (file.ends_with(".svg")) return !saveSvg(turtle, file, width);
	const Scene scene = animate(turtle, 0);
	return !savePicture(camera(scene, width)(scene.home, 0, false), file);
}

int saveGif(const Scene& scene, const std::string& file, double seconds, double zoom, int width)
{
	if (!validWidth(file, width)) return 1;
	auto paint = camera(scene, width);
	MsfGifState gif{};
	msf_gif_bgra_flag = true;
	msf_gif_begin(&gif, width, width * viewHeight / viewWidth);
	const int last = int(std::min(1e5, std::max(1.0, 25 * seconds)));
	bool painted = true;
	for (int i = 0; painted && i <= last; ++i)
	{
		const double progress = double(i) / last, size = std::pow(zoom, -progress);
		SDL_Surface* picture = paint({size * scene.home.center, size * scene.home.size}, progress * seconds, true);
		painted = picture && msf_gif_frame(&gif, static_cast<std::uint8_t*>(picture->pixels), i < last ? 4 : 200, 16,
		                                   picture->pitch);
		SDL_DestroySurface(picture);
	}
	const MsfGifResult result = msf_gif_end(&gif);
	const bool saved = painted && SDL_SaveFile(file.c_str(), result.data, result.dataSize);
	msf_gif_free(result);
	return !report(file, saved);
}

int record(const Turtle& turtle, const std::string& file, double seconds, int width)
{
	return saveGif(animate(turtle, seconds), file, seconds, 1, width);
}
}
