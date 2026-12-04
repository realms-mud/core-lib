//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
// See the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

protected void Setup()
{
    addSpecification("name", "Shadow's Legacy");
    addSpecification("source", "League of Assassins");
    addSpecification("description", "This research represents the full "
        "internalization of the League's evasion doctrine. The assassin "
        "is simply difficult to harm - their body, instincts, and "
        "training working in perfect concert to avoid or reduce "
        "every blow.");
    addPrerequisite("level",
        (["type":"level","guild":"League of Assassins","value":69]));
    addPrerequisite("/guilds/league-of-assassins/evasion/supreme-evasion.c",
        (["type":"research"]));
    addPrerequisite("/guilds/league-of-assassins/evasion/ghost-form.c",
        (["type":"research"]));
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("scope", "self");
    addSpecification("bonus dodge", 4);
    addSpecification("bonus defense", 4);
    addSpecification("bonus dexterity", 3);
    addSpecification("bonus perception", 4);
    addSpecification("bonus move silently", 5);
}
