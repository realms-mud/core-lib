//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("cart tally board");
    addAlias("yard tally");
    addDescriptionTemplate("a tidy board of cart routes and delivery marks");
    addItemTemplate("The board lists ordinary runs to Rhuendhen and "
        "Caddow Inlet. A few night departures are marked only by a small "
        "tick beside the date, without a destination.");
    addSomeLightDescriptionTemplate(
        "a cart tally board with several unexplained night marks");
    addDimLightDescriptionTemplate("a slate covered in route marks");
}
