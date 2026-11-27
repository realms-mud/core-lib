//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/items/baseItem.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("skipping-stone tally");
    addAlias("driftwood post");
    addAlias("stone tally");
    addAdjectives(({ "notched", "weathered", "driftwood" }));
    addDescriptionTemplate("a ##Adjective## post beside the river");
    addItemTemplate("Miri has cut small notches into this driftwood "
        "post, one for each stone she has seen skip twice across the "
        "river. Several fresh marks sit beside a scratched drawing of "
        "the cow's-head rock, complete with a long, unmistakable trunk.");
    addSomeLightDescriptionTemplate(
        "a driftwood post with a careful row of notches");
    addDimLightDescriptionTemplate(
        "a notched post stands beside the river");
}
