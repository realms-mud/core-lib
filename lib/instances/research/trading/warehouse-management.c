//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Warehouse Management");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers organizing stored "
        "goods and keeping warehouse records. It does not create warehouses "
        "or change storage capacity.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
