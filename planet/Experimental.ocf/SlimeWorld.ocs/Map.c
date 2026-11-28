#include Library_Map

protected func InitializeMap(proplist map)
{
	// Use the dimensions rolled from Scenario.txt.
	Draw("Sky");

	// Slime occupies the large majority of the underground world.
	var underground = {Algo = MAPALGO_Rect, X = 0, Y = 18, Wdt = map.Wdt, Hgt = map.Hgt - 18};
	underground = {Algo = MAPALGO_Turbulence, Iterations = 4, Amplitude = [0, 5], Scale = 12, Seed = Random(65536), Op = underground};
	Draw("Slime-slime", underground);

	// About fifteen percent remains familiar terrain and small liquid veins.
	DrawMaterial("Earth-earth", underground, [5, 4], 4);
	DrawMaterial("Earth-earth_spongy", underground, [4, 3], 2);
	DrawMaterial("Rock-rock", underground, [5, 3], 3);
	DrawMaterial("Granite-granite", underground, [4, 4], 3);
	DrawMaterial("Water-water", underground, [4, 2], 2);
	DrawMaterial("Lava-lava_red", underground, [3, 2], 1);

	// A dry cavern and granite floor form the protected starting base.
	Draw("Tunnel-tunnel", nil, [2, 8, 40, 17]);
	Draw("Granite-granite", nil, [2, 25, 40, 3]);

	// Anchor the end cave to the bottom so it follows the generated depth.
	var floor_y = map.Hgt - 3;
	var center_x = map.Wdt / 2;
	// Seal off generated liquid veins while keeping the cave walls diggable.
	Draw("Slime-slime", nil, [center_x - 25, floor_y - 22, 50, 22]);
	Draw("Tunnel-tunnel", {Algo = MAPALGO_Ellipse, X = center_x, Y = floor_y - 9, Wdt = 20, Hgt = 8});
	Draw("Tunnel-tunnel", nil, [center_x - 18, floor_y - 11, 36, 11]);

	// Keep the world closed and sturdy at the bottom.
	Draw("Granite-granite", nil, [0, floor_y, map.Wdt, 3]);
	return true;
}
