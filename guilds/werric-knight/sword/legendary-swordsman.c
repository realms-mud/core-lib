//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Legendary Swordsman");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "Your name is spoken with reverence in the "
        "training halls of Hillgarath. You have transcended mere mastery to achieve "
        "true legendary status - your every movement a lesson, your every strike a "
        "demonstration of what disciplined perfection can achieve. Young knights "
        "study your techniques, and veterans nod with respect when you pass.");

    addPrerequisite("guilds/werric-knight/sword/death-blow.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":31]));
    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("bonus long sword", 5);
    addSpecification("bonus hand and a half sword", 5);
    addSpecification("bonus two-handed sword", 5);
    addSpecification("bonus short sword", 5);
    addSpecification("bonus attack", 5);
    addSpecification("bonus damage", 7);
    addSpecification("bonus defense", 4);
    addSpecification("bonus parry", 4);
    addSpecification("bonus dodge", 2);

    addSpecification("affected research", ([
        "Blade Dance": 20,
        "Hurricane Slash": 20,
        "Flurry of Blades": 25,
        "Death Blow": 25
    ]));
    addSpecification("affected research type", "percentage");
}
