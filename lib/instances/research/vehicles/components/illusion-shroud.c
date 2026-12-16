//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/passiveResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Illusion Shroud");
    addSpecification("source", "vehicles");
    addSpecification("description", "This skill provides the user with the "
        "knowledge required to craft magical shrouds that conceal vehicles "
        "from view through powerful illusion magic.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
    addPrerequisite("spellcraft", (["type": "skill", "value" : 10]));
    addPrerequisite("magical essence", (["type": "skill", "value" : 7]));
    addPrerequisite("sewing", (["type": "skill", "value" : 4]));
    addPrerequisite("/lib/instances/research/vehicles/components/arcane-warding.c", 
        (["type": "research"]));

    addSpecification("limited by", (["crafting type":({ "wagon", "cart", "boat", "ship" })]));
    addSpecification("bonus crafting vehicle protection", 6);
}
