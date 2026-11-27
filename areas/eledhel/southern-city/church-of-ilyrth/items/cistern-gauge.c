//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("cistern gauge");
    addAlias("water gauge");
    addAlias("brass gauge");
    addAdjectives(({ "brass", "graduated", "damp" }));
    addDescriptionTemplate("a ##Adjective## cistern gauge");
    addItemTemplate("A brass scale is fixed to the stone beside the water. "
        "Its marks are cut deep enough to read by touch.");
    addSomeLightDescriptionTemplate("a brass scale beside the water");
    addDimLightDescriptionTemplate("a damp gauge fixed to the stone");
}
