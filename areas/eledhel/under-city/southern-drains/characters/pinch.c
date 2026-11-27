//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/monster.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Pinch");
    short("Pinch, Sabeth's terrier");
    description("Pinch noses through the silt and stops to listen at "
        "every drain opening.");
    addAlias("terrier");
    Race("dog");
    SetUpPersonaOfLevel("dog", 1);
}
