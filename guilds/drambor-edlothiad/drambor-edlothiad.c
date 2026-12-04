//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/guilds/baseGuild.c";

/////////////////////////////////////////////////////////////////////////////
public void SetupGuild()
{
    guildName("Drambor Edlothiad");
    guildClass("combat");
    addPreferredSkillType("combat");
    addPreferredSkillType("magic");

    prohibitedGuildCombinations(({ "Scion of Dhuras", "fighter", "monk", 
        "Disciple of Argloth", "Guardian of Khazurath",
        "League of Assassins", "phaedra", "ranger", "rogue", "Werric Knight",
        "Wrathguard", "necromancer", "Aegis Guard", "Hand of Bilanx" }));

    addRank("initiate", ([
        "name": "initiate",
        "title": "the Drambor Edlothiad",
        "pretitle": "Initiate",
        "next rank": "blade singer",
        "delay for next promotion": 1200
    ]));

    addRank("blade singer", ([
        "name": "blade singer",
        "title": "the Drambor Edlothiad",
        "pretitle": "Blade Singer",
        "previous rank": "initiate",
        "next rank": "spell sword",
        "delay for next promotion": 3600
    ]));

    addRank("spell sword", ([
        "name": "spell sword",
        "title": ", Spell Sword of the Drambor Edlothiad",
        "pretitle": "Spell Sword",
        "previous rank": "blade singer",
        "next rank": "high blade singer",
        "delay for next promotion": 7200
    ]));

    addRank("high blade singer", ([
        "name": "high blade singer",
        "title": ", High Blade Singer of the Drambor",
        "pretitle": "High Blade Singer",
        "previous rank": "spell sword"
    ]));

    setDefaultRank("initiate");

    addCriteria("hit points", ([
        "type": "modifier",
        "apply": "4 every level",
        "begin at level": 1
    ]));

    addCriteria("spell points", ([
        "type": "modifier",
        "apply": "4 every level",
        "begin at level": 1
    ]));

    addCriteria("stamina points", ([
        "type": "modifier",
        "apply": "3 every level",
        "begin at level": 1
    ]));

    addCriteria("weapon attack", ([
        "type": "attack",
        "apply" : "1 every 60 levels"
    ]));

    addCriteria("attribute points", ([
        "type": "attribute points",
        "apply": "1 every 5 levels"
    ]));

    addCriteria("skill points", ([
        "type": "skill points",
        "apply": "5 every level"
    ]));

    addCriteria("initial research points", ([
        "type": "research points",
        "apply": "5 at level 1"
    ]));

    addCriteria("research points", ([
        "type": "research points",
        "apply": "1 every level"
    ]));

    addCriteria("supplemental research points", ([
        "type": "research points",
        "apply": "2 every 5 levels"
    ]));

    addCriteria("blade and magic", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/drambor-edlothiad/blade-and-magic.c"
    ]));

    addCriteria("elven sorcery", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/drambor-edlothiad/elven-sorcery.c"
    ]));

    addCriteria("battle magic", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/drambor-edlothiad/battle-magic.c"
    ]));

    addCriteria("arcane warrior", ([
        "type": "research tree",
        "apply": "at level 3",
        "research tree": "/guilds/drambor-edlothiad/arcane-warrior.c"
    ]));

    addCriteria("elemental blade", ([
        "type": "research tree",
        "apply": "at level 3",
        "research tree": "/guilds/drambor-edlothiad/elemental-blade.c"
    ]));

    addCriteria("mystical defense", ([
        "type": "research tree",
        "apply": "at level 5",
        "research tree": "/guilds/drambor-edlothiad/mystical-defense.c"
    ]));

    addCriteria("elven heritage", ([
        "type": "research tree",
        "apply": "at rank blade singer",
        "research tree": "/guilds/drambor-edlothiad/elven-heritage.c"
    ]));

    addCriteria("blade enchantments", ([
        "type": "research tree",
        "apply": "at level 1",
        "research tree": "/guilds/drambor-edlothiad/blade-enchantments.c"
    ]));

    addCriteria("high blade singer", ([
        "type": "research tree",
        "apply": "at rank blade singer",
        "research tree": "/guilds/drambor-edlothiad/high-blade-singer.c"
    ]));

    addCriteria("spell sword", ([
        "type": "research tree",
        "apply": "at rank spell sword",
        "research tree": "/guilds/drambor-edlothiad/spell-sword.c"
    ]));
}
