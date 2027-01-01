#include <turtle/Explorer.hpp>
using namespace turtle;

int main()
{
	const LSystem levy{.axiom = "F",
	                   .rules = {{'F', "+F--F+"}},
	                   .angle = 45,
	                   .colors = {{100, 240, 190}, {80, 150, 255}, {210, 100, 250}}};
	return explore({.width = 2, .background = {12, 18, 38}}, levy, "Levy curve");
}
