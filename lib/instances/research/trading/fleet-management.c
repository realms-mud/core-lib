//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Fleet Management");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers maintaining "
        "records for multiple vehicles and considering their duties "
        "together. It does not change fleet size or vehicle management.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
