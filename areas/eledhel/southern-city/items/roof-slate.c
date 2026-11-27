//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("roof slates");
    addAlias("slates");
    addAdjectives(({ "gray", "overlapping", "weathered" }));
    addDescriptionTemplate("a run of ##Adjective## roof slates");
    addItemTemplate("The slate tiles overlap tightly along the roofline. "
        "One has shifted, but it is held by the ridge and does not slide "
        "underfoot.");
    addSomeLightDescriptionTemplate("overlapping gray roof slates");
    addDimLightDescriptionTemplate("a weathered run of roof tiles");
}
