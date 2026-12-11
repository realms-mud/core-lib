//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/ore-veins/gold.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    ::Setup();
    Name("claimable gold ore vein");
    enableCrewProductionForResource("gold ore", "gold-vein", "gold-ore",
        "miner", 120, 4, 24);
}
