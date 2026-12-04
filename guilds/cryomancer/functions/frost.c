//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/constructedResearchComponent.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Frost Damage");
    addSpecification("source", "cryomancer");
    addSpecification("description", "This research provides knowledge of creating spells that damage targets with biting frost.");

    addPrerequisite("/guilds/cryomancer/functions/root.c",
        (["type": "research"]));

    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("damage type", "cold");

    addSpecification("affected research", ([
        "Constructed Spell Multiplier": 35,
    ]));
    addSpecification("affected research type", "percentage");

    addSpecification("additional cooldown", 1);
    addSpecification("additional spell point cost", 3);

    addSpecification("combination descriptor", "frost");
}
