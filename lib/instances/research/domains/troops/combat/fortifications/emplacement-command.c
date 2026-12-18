//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Emplacement Command");
    addSpecification("source", "domains");
    addSpecification("description", "This research adds two points of "
        "defense to each staffed, operational fixed emplacement.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addPrerequisite(
        "/lib/instances/research/domains/troops/combat/fortifications/root.c",
        (["type": "research"]));
}
