//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Commodity Speculation");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers estimating "
        "possible changes in supply and demand and the uncertainty of "
        "speculative decisions. It grants no market or price advantage.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
