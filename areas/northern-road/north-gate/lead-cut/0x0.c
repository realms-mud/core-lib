//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/northern-road/north-gate/lead-cut/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The Lead Cut outfall opens beneath the road.");
    addFeature("/lib/environment/features/floors/stone-floor.c");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "west");
    addLeadCutClue("outfall grate", "inspectOutfall",
        "You free the outfall grate of loose road silt. A curl of stripped "
        "roof lead and scraps of copper flashing are caught in the stones.");
    addDecorator("ruined interior floor");

    addExit("north", "/areas/northern-road/north-gate/12x5.c");
    addExit("east", "/areas/northern-road/north-gate/lead-cut/1x0.c");
}
