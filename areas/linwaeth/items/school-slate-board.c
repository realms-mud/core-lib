//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("school slate board");
    addAlias("class slate");
    addDescriptionTemplate("a wide slate board dusted with chalk");
    addItemTemplate("One side holds sums for the younger pupils. On "
        "the other, Tobias has written '326: Linwaeth founded' and left "
        "a blank line for a source.");
    addSomeLightDescriptionTemplate("a slate board with a date in chalk");
    addDimLightDescriptionTemplate("a dark board marked in white chalk");
}
