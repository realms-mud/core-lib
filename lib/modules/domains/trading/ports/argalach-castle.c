//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/modules/domains/trading/tradingPort.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setPortAnchor(
        "/lib/modules/domains/trading/ports/argalach-castle.c");
    setTerrain("/lib/environment/terrain/sandy-shoreline.c");
    setShortDescription("the harbor at Argalen Keep");
    setAdditionalLongDescription(
        "Argalen Keep's harbor opens onto the eastern coast. Its dock is "
        "reached by the coastal path, with sailing routes south to Eledhel "
        "and north along the coast to Minlach and Ethyl-Tirath.");

    setPortName("argalach castle");
    setPortType("coastal");

    addTradeRoute("maritime", "Eledhel", 1, ({ "pirates" }));
    addTradeRoute("maritime", "Minlach", 3, ({ "pirates" }));
    addTradeRoute("maritime", "Ethyl-Tirath", 6, ({ "pirates" }));

    addObject("/lib/modules/domains/trading/priceBoard.c");
    addExit("east", "/areas/argalen-keep/patrol-coast/10x5.c");
    addExit("west", "/areas/argalach-castle/grounds/0x2.c");

    ::Setup();
}
