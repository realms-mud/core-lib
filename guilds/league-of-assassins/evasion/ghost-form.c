//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
// See the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/sustainedResearchItem.c";

protected void Setup()
{
    addSpecification("name", "Ghost Form");
    addSpecification("source", "League of Assassins");
    addSpecification("description", "This research provides the user with "
        "the highest sustained evasion technique. While in ghost form, "
        "the assassin moves with absolute silence and seeming "
        "insubstantiality. Strikes that should land find only empty "
        "space as the assassin flows around them.");
    addPrerequisite("level",
        (["type":"level","guild":"League of Assassins","value":57]));
    addPrerequisite("/guilds/league-of-assassins/evasion/phantom-steps.c",
        (["type":"research"]));
    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 40);
    addSpecification("cooldown", 8);
    addSpecification("command template", "ghost form");
    addSpecification("use ability activate message",
        "##InitiatorName## ##Infinitive::become## eerily "
        "silent and seem to blur at the edges.");
    addSpecification("use ability deactivate message",
        "##InitiatorName## ##Infinitive::solidify## back into "
        "full presence.");
    addSpecification("bonus move silently", 18);
    addSpecification("bonus hide", 14);
    addSpecification("bonus dodge", 6);
    addSpecification("bonus defense", 5);
    addSpecification("per hit received cost", (["stamina points": 4]));
    addSpecification("per hit received multiplier", 1.2);
}
