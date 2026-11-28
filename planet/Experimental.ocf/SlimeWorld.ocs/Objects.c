func InitializeObjects()
{
	var cabin = CreateObjectAbove(WoodenCabin, 82, 100, NO_OWNER);
	if (cabin) cabin->MakeInvincible();

	var flagpole = CreateObjectAbove(Flagpole, 22, 100, NO_OWNER);
	if (flagpole) flagpole->MakeInvincible();

	var chest = CreateObjectAbove(Chest, 150, 100, NO_OWNER);
	if (chest)
	{
		chest->CreateContents(Pickaxe);
		chest->CreateContents(Hammer);
		chest->CreateContents(Axe);
		chest->CreateContents(DynamiteBox);
		chest->CreateContents(Firestone, 12);
		chest->CreateContents(Dynamite, 8);
		chest->CreateContents(Loam, 4);
	}
	return true;
}
