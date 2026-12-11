//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Magical Storage");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers theories about "
        "enchantment and the preservation of stored goods. It does not "
        "create magical storage or change item behavior.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
