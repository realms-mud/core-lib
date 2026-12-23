//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/traits/baseTrait.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("type", "professional");
    addSpecification("name", "apprentice weaponsmith");
    addSpecification("description", "You are a novice weaponsmith");
    addSpecification("root", "weaponsmith");
    addSpecification("opinion", 1);
    addSpecification("bonus weapon smithing", 5);
}
