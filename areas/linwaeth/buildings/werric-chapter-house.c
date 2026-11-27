//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/buildings/baseBuilding.c";

protected void Setup()
{
    Name("Werric Chapter House");
    InteriorType("granite building");
    setFloorPlanType("guild");
    addAdjectives(({ "low", "weathered", "whitewashed", "stone" }));
    addDescriptionTemplate("a ##Adjective## Werric chapter house");
    addItemTemplate("The chapter house is modest beside the town's "
        "market buildings. Its doors are kept clear for messengers, "
        "squires, and travelers seeking the Werric road.");
    addSomeLightDescriptionTemplate(
        "a quiet stone chapter house with a crossed-swords sign");
    addDimLightDescriptionTemplate("a low stone hall with a marked door");
}
