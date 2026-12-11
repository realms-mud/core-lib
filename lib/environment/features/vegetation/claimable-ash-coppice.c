//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/vegetation/ash-coppice.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    ::Setup();
    Name("claimable managed ash coppice");
    enableCrewProductionForResource("ash", "ash-coppice", "ash-wood",
        "forester", 96, 3, 24);
}
