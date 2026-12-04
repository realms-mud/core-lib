//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
// See the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/sustainedResearchItem.c";

protected void Setup()
{
    addSpecification("name", "Predatory Stance");
    addSpecification("source", "League of Assassins");
    addSpecification("description", "This research provides the assassin with "
        "a sustained combat stance modeled on the movements of a "
        "hunting predator - fluid, economical, and always ready "
        "to strike.");
    addPrerequisite("level",(["type":"level","guild":"League of Assassins","value":39]));
    addPrerequisite("/guilds/league-of-assassins/assassin-path/shadow-discipline.c",(["type":"research"]));
    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 25);
    addSpecification("cooldown", 6);
    addSpecification("command template", "predatory stance");
    addSpecification("use ability activate message",
        "##InitiatorName## ##Infinitive::shift## into a predatory "
        "hunting stance.");
    addSpecification("use ability deactivate message",
        "##InitiatorName## ##Infinitive::relax## out of the "
        "predatory stance.");
    addSpecification("bonus dodge", 4);
    addSpecification("bonus defense", 3);
    addSpecification("bonus move silently", 6);
    addSpecification("bonus hide", 5);
    addSpecification("per hit received cost", (["stamina points": 3]));
    addSpecification("per hit received multiplier", 1.1);
}