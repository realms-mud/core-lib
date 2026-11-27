//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/monster.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Smokeback");
    short("Smokeback, a young black-bear sow with a singed stripe");
    description("A young black bear with a long singed stripe down her "
        "back. She is tense at the den mouth, but her tracks grow faint "
        "where the ravine opens into the woods.");
    Gender("female");
    SetUpPersonaOfLevel("black bear", 10);
}
