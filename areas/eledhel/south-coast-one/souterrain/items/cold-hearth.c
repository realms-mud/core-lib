//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("cold hearth");
    addAlias("hearth");
    addDescriptionTemplate("a cold hearth set into old stone");
    addItemTemplate("The shallow hearth has long been cold. Soot remains "
        "in its cracks, and a badger has made a dry hollow beside it.");
    addSomeLightDescriptionTemplate("a cold stone hearth");
    addDimLightDescriptionTemplate("a shallow hollow blackened by soot");
}
