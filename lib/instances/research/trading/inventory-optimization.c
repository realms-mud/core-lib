//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Inventory Optimization");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers tracking stock, "
        "planning replenishment, and avoiding unnecessary reserves. It does "
        "not change stock or production.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
