//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("burned wagon iron");
    addAlias("scorched iron");
    addDescriptionTemplate("bent iron straps blackened by an old fire");
    addItemTemplate("The iron has rusted into the ditch. Its age and "
        "heat damage leave no usable marks or evidence.");
    addSomeLightDescriptionTemplate("rusted wagon straps in the ditch");
    addDimLightDescriptionTemplate("dark iron half-buried in the grass");
}
