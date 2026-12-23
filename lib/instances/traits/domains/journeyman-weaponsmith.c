//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/traits/baseTrait.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("type", "professional");
    addSpecification("name", "journeyman weaponsmith");
    addSpecification("description", "You are an adept weaponsmith");
    addSpecification("root", "weaponsmith");
    addSpecification("opinion", 1);
    addSpecification("bonus weapon smithing", 10);
    addSpecification("bonus metal crafting", 5);
}
