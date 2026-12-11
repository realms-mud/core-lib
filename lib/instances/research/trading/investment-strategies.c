//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Investment Strategies");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers weighing risks, "
        "time horizons, and diversification when considering investments. It "
        "does not create investments or change returns.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
