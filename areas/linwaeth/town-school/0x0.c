//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("Tobias Quill's classroom");
    addDecorator("keep interior north-east corner hallway");
    addItem("/lib/environment/items/furniture/long-table.c", "none");
    addItem("/areas/linwaeth/items/school-slate-board.c", "north");
    addObject("/areas/linwaeth/characters/tobias-quill.c");
    addExit("north", "/areas/linwaeth/11x5.c");
    addExit("east", "/areas/linwaeth/town-school/1x0.c");
}
