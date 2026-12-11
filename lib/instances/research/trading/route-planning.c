//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Route Planning");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers comparing routes, "
        "travel time, and expected costs before a journey. It does not "
        "travel time, routes, or encounters.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
