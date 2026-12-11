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
    addFeature("/lib/environment/features/water/shallow-ford.c", "south");
    addItem("/lib/environment/items/objects/broken-cart.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-02/19x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-02/21x2.c");
}

/////////////////////////////////////////////////////////////////////////////
public int investigate(string subject)
{
    int handled = 0;
    if (stringp(subject) &&
        member(({ "broken cart", "cart" }), lower_case(subject)) >= 0)
    {
        handled = 1;
        if (objectp(this_player()))
        {
            tell_object(this_player(), "The hub split from the weight of "
                "the loaded cart. Its harness was unbuckled and laid "
                "aside, and the missing slat fits the gap beside the "
                "ford stones. Shallow bootprints continue over the "
                "bridge; there is no sign of a struggle or a dragged "
                "traveler.\n");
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
