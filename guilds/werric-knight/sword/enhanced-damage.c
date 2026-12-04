//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Enhanced Damage");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "Your understanding of leverage, edge alignment, "
        "and target anatomy allows you to deal significantly more damage with "
        "every strike. Each cut bites deeper than before.");

    addSpecification("limited by", (["equipment":({ "dagger", "short sword",
        "long sword", "hand and a half sword", "two-handed sword" }) ]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Werric Knight",
            "value": 13
        ]));
    addPrerequisite("/guilds/werric-knight/sword/blade-focus.c",
        (["type": "research"]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus damage", 6);

    addSpecification("affected research", ([
        "Precise Strike": 10,
        "Discipline Cut": 10,
        "Perfect Strike": 15,
        "Crossed Swords": 15,
        "Riposte": 12,
        "Counterattack": 12
    ]));
    addSpecification("affected research type", "percentage");
}
