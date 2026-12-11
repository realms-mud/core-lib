//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Storage Expansion");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers planning storage "
        "needs and comparing the costs of expanding a store. It does not "
        "build or expand storage.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
