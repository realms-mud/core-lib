//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/vegetation/ash-coppice.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    ::Setup();
    Name("claimable managed ash coppice");
    enableCrewProductionForResourceWithSchedule("ash", "ash-coppice",
        "ash-wood", "forester", ([
            "reserve": 96,
            "output per cycle": 3,
            "capacity": 24,
            "cycle seconds": 6 * 60 * 60,
            "seasons": ({ "winter" })
        ]));
}
