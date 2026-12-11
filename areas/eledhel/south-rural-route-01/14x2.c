//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-01/13x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-01/15x2.c");
}

/////////////////////////////////////////////////////////////////////////////
public int investigate(string subject)
{
    int handled = 0;
    if (stringp(subject) &&
        member(({ "boundary stone", "stone" }), lower_case(subject)) >= 0)
    {
        handled = 1;
        if (objectp(this_player()))
        {
            tell_object(this_player(), "The stone's cut line is older "
                "than the pasture wall. Fresh turf lies on both sides "
                "of its base, and the marker has not been shifted. The "
                "common grazing boundary still follows the old survey.\n");
        }
    }
    return handled;
}

/////////////////////////////////////////////////////////////////////////////
public void init()
{
    environment::init();
    add_action("investigate", "investigate");
}
