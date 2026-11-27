//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/npc.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Aldous Pike");
    short("Aldous Pike, master lime-burner");
    description("Aldous tends Kiln Bank's old limestone kiln, with "
        "white dust settled into the creases of his face and coat. "
        "His lease comes due at midsummer. He has noticed that his "
        "fuel bills fell sharply, but is careful not to ask why.");
    Gender("male");
    Race("human");
    SetUpPersonaOfLevel("farmer", 2);
}
