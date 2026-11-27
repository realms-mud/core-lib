//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/items/book.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    set("name", "Mairen's flag primer");
    set("short", "a weatherproof flag primer");
    set("title", "Mairen Thal's Road Flag Primer");
    set("aliases", ({ "flag primer", "signal primer", "book" }));
    set("long", "A slim book of signal patterns, with practical notes "
        "written in Mairen Thal's careful hand.");
    addChapter("Reading a Road Signal",
        "A blue field crossed by a white bar means the pass is open. "
        "Red means hold traffic until a guide can see the turn. A flag "
        "must be read from the road, not from the shelf where it is "
        "raised. If weather hides the mark, keep the warning in place "
        "and send a runner to the next station.");
    addChapter("Five Wolves",
        "When signal stations work as one, pass the mark in the order "
        "the road bends. A clear view is more useful than a quick guess. "
        "If one station cannot see the next, use the agreed runner route "
        "and record the time of each change.");
}
