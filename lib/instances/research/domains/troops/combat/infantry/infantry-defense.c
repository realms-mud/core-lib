//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Infantry Defense Training");
    addSpecification("source", "domains");
    addSpecification("description", "This research improves the defensive "
        "effectiveness of infantry units.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addPrerequisite(
        "/lib/instances/research/domains/troops/combat/infantry/root.c",
        (["type": "research"]));

    addSpecification("bonus defense", 1);
}
