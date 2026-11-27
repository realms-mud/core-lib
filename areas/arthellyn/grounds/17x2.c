//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("village road corner NE");
    setShortDescription("The brown silt seam below the falls");
    addFeature("/lib/environment/features/water/brook.c");
    addInvestigationClue("brown silt seam",
        "/areas/arthellyn/quests/lifts-last-pin.c", "checkSiltSeam",
        "A narrow brown seam stains the brook's pale stones just below "
        "the spray line. The deposit gathers in the same fine grit seen "
        "on the lift rail; the spring itself remains out of view.");
    addExit("east", "/areas/arthellyn/grounds/18x2.c");
    addExit("north", "/areas/arthellyn/grounds/17x1.c");
}
