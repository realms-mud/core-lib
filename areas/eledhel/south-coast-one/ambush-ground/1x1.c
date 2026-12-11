//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("Hanna Lendral's cottage beside the cairn");
    addDecorator("village cottage");
    addItem("/lib/environment/items/furniture/book-shelf.c", "north");
    addObject("/areas/items/books/heroes-of-the-eastern-lands.c");
    addObject(
        "/areas/eledhel/south-coast-one/characters/hanna-lendral.c");
    addExit("north", "/areas/eledhel/south-coast-one/ambush-ground/1x0.c");
}
