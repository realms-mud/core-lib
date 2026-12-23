//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/traits/baseTrait.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("type", "professional");
    addSpecification("name", "apprentice armorer");
    addSpecification("description", "You are a novice armorer");
    addSpecification("root", "armorer");
    addSpecification("opinion", 1);
    addSpecification("bonus armorer", 5);
}
