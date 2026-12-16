//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/items/book.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    set("name", "Book");
    set("short", "Book");
    set("title", "Book");
    set("aliases", ({ "book" }));
    set("value", 5);
    set("blueprint", "book");
}
