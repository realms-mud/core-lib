//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public int investigate(string subject)
{
    int handled = 0;
    if (stringp(subject) && lower_case(subject) == "old ford marker")
    {
        handled = 1;
        tell_object(this_player(), "The board's iron shoe is torn away, "
            "and the back of the post is scoured with river silt. The "
            "fresh drag marks run upstream toward the landing; the sign "
            "was likely shifted by floodwater, not by a hand changing "
            "the ford warning. Miller Nereth keeps the Dhorlen water "
            "notes and can compare them with the landing ropes.\n");
    }
    return handled;
}

/////////////////////////////////////////////////////////////////////////////
public void init()
{
    environment::init();
    add_action("investigate", "investigate");
}

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/water/river.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "north");

    addExit("west", "/areas/eledhel/south-rural-route-06/19x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-06/21x2.c");
}
