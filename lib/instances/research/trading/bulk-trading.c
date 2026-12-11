//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Bulk Trading");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers the planning risks "
        "and record keeping involved in larger orders. It does not change "
        "order sizes, prices, or settlement.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
