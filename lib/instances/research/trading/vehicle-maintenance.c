//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Vehicle Maintenance");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers routine inspection "
        "and maintenance planning for commercial vehicles. It does not "
        "repair vehicles or change their condition.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
