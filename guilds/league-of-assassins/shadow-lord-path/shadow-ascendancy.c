//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
// See the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/sustainedResearchItem.c";

protected void Setup()
{
    addSpecification("name", "Shadow Ascendancy");
    addSpecification("source", "League of Assassins");
    addSpecification("description", "This research represents the ultimate "
        "sustained state of the shadow lord. In shadow ascendancy, "
        "the assassin becomes a force of nature - a predator at "
        "the apex of every possible skill they have developed.");
    addPrerequisite("level",(["type":"level","guild":"League of Assassins","value":91]));
    addPrerequisite("/guilds/league-of-assassins/shadow-lord-path/inexorable.c",(["type":"research"]));
    addSpecification("scope", "self");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addSpecification("stamina point cost", 40);
    addSpecification("cooldown", 9);
    addSpecification("command template", "shadow ascendancy");
    addSpecification("use ability activate message",
        "##InitiatorName## ##Infinitive::ascend## to shadow "
        "ascendancy, the pinnacle of the League's killing art.");
    addSpecification("use ability deactivate message",
        "##InitiatorName## ##Infinitive::descend## from "
        "shadow ascendancy.");
    addSpecification("bonus attack", 12);
    addSpecification("bonus damage", 12);
    addSpecification("bonus dodge", 5);
    addSpecification("bonus defense", 4);
    addSpecification("bonus dagger", 6);
    addSpecification("bonus short sword", 6);
    addSpecification("per hit landed cost", (["stamina points": 4]));
    addSpecification("per hit received cost", (["stamina points": 6]));
    addSpecification("per hit received multiplier", 1.25);
}