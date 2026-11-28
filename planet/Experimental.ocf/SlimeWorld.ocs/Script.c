protected func Initialize()
{
	var goal = CreateObject(Goal_Parkour, 0, 0, NO_OWNER);
	goal->SetStartpoint(105, 78);
	// The cave is centered above the granite floor, regardless of map height.
	goal->SetFinishpoint(LandscapeWidth() / 2, LandscapeHeight() - 32);

	PlaceObjects(SlimeEgg, 36, "Slime");

	// Shallow deposits just outside the starting base, with more deeper underground.
	PlaceObjects(Firestone, 16, "Slime", 174, 82, LandscapeWidth() - 174, 70);
	PlaceObjects(Dynamite, 8, "Slime", 174, 82, LandscapeWidth() - 174, 70);
	PlaceObjects(Firestone, 32, "Slime", 0, 152);
	PlaceObjects(Dynamite, 16, "Slime", 0, 152);
	ScheduleCall(nil, Global.SlimeWorldRain, RandomX(125, 230), 1);
	return true;
}

protected func InitializePlayer(int plr)
{
	SetPlayerZoomByViewRange(plr, LandscapeWidth(), nil, PLRZOOM_Direct | PLRZOOM_LimitMax);
	SetPlayerViewLock(plr, true);
	if (GetPlayerType(plr) == C4PT_User)
		ScheduleCall(nil, Scenario.ShowDigIntro, 2 * 36, 1, plr);
	return true;
}

protected func OnPlayerRespawn(int plr, object checkpoint)
{
	var clonk = GetCrew(plr);
	if (clonk) clonk->CreateContents(Shovel);
}

func ShowDigIntro(int plr)
{
	var clonk = GetCursor(plr) ?? GetCrew(plr);
	if (!clonk) return;

	var text = Format("<c %x>%s:</c> %s", clonk->GetColor(), clonk->GetName(), "$DigIntro$");
	// Use the portrait and frame of a dialogue box without opening a menu.
	CustomMessage(text, nil, plr, 150, 150, nil, GUI_MenuDeco, clonk->~GetPortrait() ?? clonk);
	Sound("Slime::LetsDigToTheBottom", { global = true, player = plr });
}

protected func OnGoalsFulfilled()
{
	Sound("Slime::Phew_i_did_it", { global = true });
	// Let the 2.11-second clip finish before the results screen.
	ScheduleCall(nil, Scenario.FinishSlimeWorld, 84, 1);
	return true;
}

func FinishSlimeWorld()
{
	GameOver();
}

global func SlimeWorldRain()
{
	for (var i = RandomX(1, 3); i > 0; --i)
	{
		// Drop outside the starting shelter.
		var x = RandomX(174, LandscapeWidth() - 12);
		if (!GBackSky(x, 8)) continue;
		var ball = CreateObject(SlimeBall, x, 8, NO_OWNER);
		if (!ball) continue;
		ball->SetXDir(RandomX(-35, 35), 100);
		ball->SetYDir(175, 100);
	}
	ScheduleCall(nil, Global.SlimeWorldRain, RandomX(180, 330), 1);
}
