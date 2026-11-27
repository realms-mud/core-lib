//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/realizations/monster.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    Name("Duchess");
    short("Duchess, Sabeth's terrier");
    description("Duchess sits beside Sabeth's sack, surveying the "
        "culvert as if she owns it.");
    addAlias("terrier");
    Race("dog");
    SetUpPersonaOfLevel("dog", 1);
}
