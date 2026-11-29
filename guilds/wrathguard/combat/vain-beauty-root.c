//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

protected void Setup()
{
    addSpecification("name", "Vain Beauty");
    addSpecification("source", "Wrathguard");
    addSpecification("description", "The foundation of Seilyndria's seductive "
        "power - mastery of charm, domination, and the beauty of ruin.");
    addSpecification("research type", "tree root");
    addSpecification("scope", "self");
    addSpecification("effect", "enchantment");
}
