//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Argloth's Shroud");
    addSpecification("source", "Disciple of Argloth");
    addSpecification("description", "This research is the ultimate expression of the Blood Veil - Argloth's own personal shroud technique, passed down through blood memory to the most devoted disciples.");

    addPrerequisite("/guilds/disciple-of-argloth/blood-veil/dark-covenant-veil",
        (["type": "research"]));
    addPrerequisite("level",
        (["type": "level",
          "guild": "Disciple of Argloth",
          "value": 40
        ]));

    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("bonus soak", 12);
    addSpecification("bonus armor class", 14);
    addSpecification("bonus defense class", 12);
    addSpecification("bonus resist magical", 10);
    addSpecification("bonus resist undead", 8);
    addSpecification("bonus hit points", 80);
    addSpecification("bonus spell points", 80);
    addSpecification("affected research type", "percentage");
    addSpecification("affected research", ([
        "Blood Veil": 30,
        "The Last Covenant": 20,
        "Dark Covenant Veil": 15,
    ]));
}
