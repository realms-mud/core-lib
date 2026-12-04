//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Supreme Blade");
    addSpecification("source", "ranger");
    addSpecification("description", "This skill provides the ranger "
        "with the knowledge of supreme blademanship.");

    addPrerequisite("/guilds/ranger/blade-work/death-dealer.c",
        (["type": "research"]));

    addSpecification("limited by",
        (["equipment":({ "short sword", "long sword", "hand and a half sword", "two-handed sword", "dagger" })]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "ranger",
            "value": 59
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus attack", 4);
    addSpecification("bonus damage", 4);
}
