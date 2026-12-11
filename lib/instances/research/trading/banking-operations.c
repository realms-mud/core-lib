//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Banking Operations");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers keeping financial "
        "records and understanding common banking transactions. It does not "
        "change balances or banking services.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
