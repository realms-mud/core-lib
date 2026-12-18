//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Cavalry Defense Training");
    addSpecification("source", "domains");
    addSpecification("description", "This research improves cavalry "
        "formation defensive effectiveness.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addPrerequisite(
        "/lib/instances/research/domains/troops/combat/cavalry/root.c",
        (["type": "research"]));
}
