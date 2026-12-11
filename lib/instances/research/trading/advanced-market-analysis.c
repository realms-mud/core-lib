//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Advanced Market Analysis");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers comparing several "
        "markets and evaluating uncertainty in price and supply information. "
        "It does not alter market calculations.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
