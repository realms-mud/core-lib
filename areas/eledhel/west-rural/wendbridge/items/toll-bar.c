//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("toll bar");
    addAlias("oak toll bar");
    addAlias("road barrier");
    addAdjectives(({ "oak", "raised", "heavy", "weathered" }));
    addDescriptionTemplate("a ##Adjective## toll bar beside the bridge");
    addItemTemplate("The oak arm swings across the bridge approach when "
        "the warden calls for a toll. Its iron hinge is well-greased.");
}
