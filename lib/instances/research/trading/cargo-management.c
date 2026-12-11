//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Cargo Management");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers planning cargo "
        "loads, keeping records, and accounting for available capacity. It "
        "does not change cargo handling or capacity.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
