//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Market Analysis");
    addSpecification("source", "trading");
    addSpecification("description", "This research introduces ways to "
        "compare market conditions and interpret quoted prices. It does "
        "not change market prices or settlement.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
