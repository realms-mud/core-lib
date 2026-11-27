//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The old caravan shed");
    addDecorator("village square");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addInvestigationClue("packed crates",
        "/areas/linwaeth/quests/winter-for-the-camp.c",
        "inspectWinterShed",
        "Behind the old straw sits a row of crates with fresh cart-yard "
        "marks. They leave just enough room for a family to bed down, but "
        "not until someone moves the load.");
    addExit("east", "/areas/linwaeth/12x8.c");
}
