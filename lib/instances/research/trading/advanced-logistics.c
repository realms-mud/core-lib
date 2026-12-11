//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Advanced Logistics");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers coordinating "
        "vehicle schedules, cargo needs, and expected deliveries. It does "
        "not schedule or dispatch trade runs.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
