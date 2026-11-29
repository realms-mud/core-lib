//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
// See the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Poison Craft");
    addSpecification("source", "League of Assassins");
    addSpecification("description", "This research establishes the "
        "assassin's foundation in the craft of poisons. Through the "
        "study of chemistry and herbalism, the assassin learns to "
        "identify, prepare, and apply toxic substances with precision.");

    addSpecification("research type", "tree root");
    addSpecification("scope", "self");

    addSpecification("bonus chemistry", 2);
    addSpecification("bonus herbalism", 2);
}
