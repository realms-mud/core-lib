//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Avatar of Nature");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the knowledge of becoming an avatar of nature's fury.");

    addPrerequisite("/guilds/ranger/elemental-arrows/force-of-elements.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 69
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("limited by", (["equipment":({"bow"})]));
    addSpecification("bonus fire enchantment", 6);
    addSpecification("bonus cold enchantment", 6);
    addSpecification("bonus electricity enchantment", 6);
    addSpecification("bonus acid enchantment", 6);
    addSpecification("bonus damage", 5);
}
