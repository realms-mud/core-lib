//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Amplified Destruction");
    addSpecification("source", "mage");
    addSpecification("description", "This skill provides the mage with "
        "knowledge that amplifies all destruction-based abilities.");

    addPrerequisite("level",
        (["type": "level",
            "guild": "mage",
            "value": 9
        ]));
    addPrerequisite("/guilds/mage/destruction/destruction-theory.c",
        (["type": "research"]));

    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("affected research", ([
        "Destructive Bolt": 40,
        "Ruinous Lash": 40,
        "Entropic Pulse": 40,
        "Chaos Burst": 40,
        "Disintegrate": 40,
        "Entropy Wave": 40,
        "Ruinous Storm": 40,
        "Obliteration": 40,
        "Total Destruction": 40,
    ]));
    addSpecification("affected research type", "percentage");
}
