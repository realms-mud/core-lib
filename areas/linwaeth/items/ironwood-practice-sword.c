//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("ironwood practice sword");
    addAlias("practice sword");
    addDescriptionTemplate("an ironwood practice sword with a balanced grip");
    addItemTemplate("The blunt practice blade is weighted to teach a "
        "student to feel the grain. It is not made for a real fight.");
    addSomeLightDescriptionTemplate(
        "a balanced ironwood practice sword rests in the yard");
    addDimLightDescriptionTemplate("a dark wooden sword leans nearby");
}
