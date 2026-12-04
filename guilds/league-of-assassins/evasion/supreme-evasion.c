//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
// See the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

protected void Setup()
{
    addSpecification("name", "Supreme Evasion");
    addSpecification("source", "League of Assassins");
    addSpecification("description", "This research represents the pinnacle "
        "of the League's evasion arts. The assassin exists in a "
        "perpetual state of optimized defensive positioning, their "
        "body automatically adjusting to minimize exposure to harm.");
    addPrerequisite("level",
        (["type":"level","guild":"League of Assassins","value":53]));
    addPrerequisite("/guilds/league-of-assassins/evasion/ethereal-grace.c",
        (["type":"research"]));
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("scope", "self");
    addSpecification("bonus dodge", 4);
    addSpecification("bonus defense", 4);
    addSpecification("bonus dexterity", 3);
    addSpecification("bonus perception", 4);
    addSpecification("bonus move silently", 4);
}
