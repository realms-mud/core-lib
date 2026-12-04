//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Truly Unbreakable");
    addSpecification("source", "Guardian of Khazurath");
    addSpecification("description", "This skill represents the pinnacle of the unbreakable path - the Guardian has become something beyond mortal limits. No force, no wound, no despair can break them. They endure as the mountain endures - forever.");

    addPrerequisite("/guilds/guardian-of-khazurath/unbreakable/undying-will.c",
        (["type": "research"]));

    addPrerequisite("level",
        (["type": "level",
            "guild": "Guardian of Khazurath",
            "value": 70
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus defense", 5);
    addSpecification("bonus soak", 5);
    addSpecification("bonus constitution", 7);
    addSpecification("bonus hit points", 100);
}
