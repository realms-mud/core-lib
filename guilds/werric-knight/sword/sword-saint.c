//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Sword Saint");
    addSpecification("source", "Werric Knight");
    addSpecification("description", "You have achieved a level of mastery that "
        "borders on the divine. Your blade is no longer merely a weapon but an "
        "extension of your very soul, moving with a perfection that defies mortal "
        "limitations. Bards will sing of your deeds, historians will chronicle your "
        "battles, and future generations of knights will aspire to reach even a "
        "fraction of your legendary prowess.");

    addPrerequisite("guilds/werric-knight/sword/perfect-form.c",
        (["type": "research"]));
    addPrerequisite("guilds/werric-knight/sword/legendary-swordsman.c",
        (["type": "research"]));
    addPrerequisite("/guilds/werric-knight/werric-knight.c",
        (["type": "guild", "level":31]));
    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);

    addSpecification("bonus long sword", 6);
    addSpecification("bonus hand and a half sword", 6);
    addSpecification("bonus two-handed sword", 6);
    addSpecification("bonus short sword", 6);
    addSpecification("bonus attack", 6);
    addSpecification("bonus damage", 8);
    addSpecification("bonus defense", 5);
    addSpecification("bonus parry", 5);
    addSpecification("bonus dodge", 3);

    addSpecification("affected research", ([
        "Perfect Form": 30,
        "Ultimate Strike": 30
    ]));
    addSpecification("affected research type", "percentage");
}
