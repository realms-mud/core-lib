//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/persistedActiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Dirge of Ruin");
    addSpecification("source", "runeskald");
    addSpecification("description", "The runeskald sings a mournful dirge "
        "foretelling a single enemy's doom, sapping their will to fight. "
        "Inflicts a sustained penalty to their attack and defense.");

    addPrerequisite("singing",
        (["type": "skill", "value": 3]));
    addPrerequisite("/guilds/runeskald/song-of-power/root.c",
        (["type": "research"]));

    addSpecification("scope", "targeted");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("command template", "sing dirge of ruin ##Target##");
    addSpecification("use ability message",
        "##InitiatorName## ##Infinitive::sing## a mournful dirge, filling ##TargetName## with dread.");
    addSpecification("spell point cost", 20);

    addSpecification("penalty to attack", 3);
    addSpecification("penalty to defense", 2);
    addSpecification("duration", 25);

    addSpecification("modifiers", ({
        ([
            "type": "skill",
            "name": "singing",
            "formula": "logarithmic",
            "rate": 1.05
        ]),
        ([
            "type": "attribute",
            "name": "charisma",
            "formula": "additive",
            "rate": 0.04
        ])
    }));
}
