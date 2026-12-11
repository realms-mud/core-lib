//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Vehicle Crew Management");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers assigning work "
        "roles and tracking crew responsibilities. It does not change crew "
        "assignments or vehicle operation.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
