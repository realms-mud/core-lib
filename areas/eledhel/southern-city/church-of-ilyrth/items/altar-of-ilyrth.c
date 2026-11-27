//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("altar of Ilyrth");
    addAlias("water altar");
    addAdjectives(({ "blue-stone", "shallow", "clear-water" }));
    addDescriptionTemplate("a ##Adjective## altar");
    addItemTemplate("A shallow basin of clear water rests on a blue-stone "
        "plinth. Visitors leave fresh water here for the sick and for "
        "sailors setting out to sea.");
    addSomeLightDescriptionTemplate("a basin of water on a blue-stone "
        "plinth");
    addDimLightDescriptionTemplate("a low altar with a shallow basin");
}
