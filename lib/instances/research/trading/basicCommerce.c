//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Basic Commerce");
    addSpecification("source", "trading");
    addSpecification("description", "This research introduces the "
        "principles of trade, commercial planning, and responsible exchange. "
        "It is informational and does not change trade operations.");
    addSpecification("research type", "tree root");
}
