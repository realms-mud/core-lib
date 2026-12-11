//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Merchant Banking");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers the role of "
        "merchant banks in organizing payments, records, and commercial "
        "relationships. It does not add a banking service.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
