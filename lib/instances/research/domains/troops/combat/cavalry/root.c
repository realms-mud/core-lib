//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Cavalry Research I");
    addSpecification("source", "domains");
    addSpecification("description", "This research provides the user with "
        "the foundation required to improve cavalry formations.");
    addSpecification("research type", "granted");
    addPrerequisite(
        "/lib/instances/research/domains/troops/troops/basicTroops.c",
        (["type": "research"]));
}
