//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("child's knife");
    addAlias("small knife");
    addDescriptionTemplate("a small, worn child's knife");
    addItemTemplate("The little blade is dulled from years in a hiding "
        "place. Three sets of initials have been cut into the handle, "
        "and a scrap of paper lists the boys young Inaeus meant to fight.");
    addSomeLightDescriptionTemplate(
        "a small child's knife with initials worn into its handle");
    addDimLightDescriptionTemplate("a small knife lies in the dust");
}
