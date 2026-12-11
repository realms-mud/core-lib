//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("Edwy Pruett's dry nook is hidden behind the "
        "culvert's old stonework.");
    addFeature("/lib/environment/features/floors/stone-floor.c");
    addItem("/lib/environment/items/furniture/cupboard-bed.c", "west");
    addObject("/areas/northern-road/north-gate/lead-cut/characters/"
        "edwy-pruett.c");
    addDecorator("ruined interior floor");

    addExit("west", "/areas/northern-road/north-gate/lead-cut/1x0.c");
    addExit("east", "/areas/northern-road/north-gate/lead-cut/3x0.c");
}
