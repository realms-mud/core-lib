//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Elemental Convergence");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the knowledge of converging elemental forces.");

    addPrerequisite("/guilds/ranger/elemental-arrows/elemental-precision.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 33
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("limited by", (["equipment":({"bow"})]));
    addSpecification("bonus fire enchantment", 4);
    addSpecification("bonus cold enchantment", 4);
    addSpecification("bonus electricity enchantment", 4);
    addSpecification("bonus acid enchantment", 4);
}
