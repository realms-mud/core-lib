//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Contract Negotiation");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers reviewing terms, "
        "responsibilities, and delivery expectations before accepting a "
        "commercial agreement. It does not change contract outcomes.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
