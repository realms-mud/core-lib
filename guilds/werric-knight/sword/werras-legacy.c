//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Werra's Legacy");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You have become the living embodiment of King "
        "Werra's martial philosophy - the synthesis of all his teachings, the fulfillment "
        "of all his ideals. In you, his legacy lives on: the perfect union of discipline "
        "and skill, of duty and excellence, of humility and prowess. When you take up "
        "your blade, you carry with you the weight of Hillgarath's greatest tradition "
        "and the honor of its most legendary king.");

    addPrerequisite("guilds/werric-knight/sword/sword-saint.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":39]));
    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("bonus long sword", 8);
    addSpecification("bonus hand and a half sword", 8);
    addSpecification("bonus two-handed sword", 8);
    addSpecification("bonus short sword", 8);
    addSpecification("bonus attack", 8);
    addSpecification("bonus damage", 10);
    addSpecification("bonus defense", 6);
    addSpecification("bonus parry", 6);
    addSpecification("bonus dodge", 4);

    addSpecification("affected research", ([
        "Precise Strike": 25,
        "Perfect Strike": 25,
        "Crossed Swords": 25,
        "Critical Strike": 30,
        "Blade Tempest": 30,
        "Surgical Strike": 30,
        "Blade Dance": 30,
        "Hurricane Slash": 35,
        "Death Blow": 35,
        "Flurry of Blades": 35,
        "Ultimate Strike": 40
    ]));
    addSpecification("affected research type", "percentage");
}
