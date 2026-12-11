//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

/////////////////////////////////////////////////////////////////////////////
void MiningCompanyLegacyProductIsMigrated()
{
    int completedAt = time() - 60;
    mapping holding = ([
        "upgrades": ([
            "mine": ([
                "name": "mining company",
                "construction completion": completedAt
            ])
        ])
    ]);
    mapping holdings = ([ "eledhel trading post": holding ]);
    object service = getService("dueWork");

    ExpectEq(1, service->initializeDomainFacilityWorkOrders(holdings,
        time()));
    holding["facility work orders"]["mining company"]["product"] = "metal";

    ExpectEq(0, service->initializeDomainFacilityWorkOrders(holdings,
        time()));
    ExpectEq("/lib/instances/items/materials/metal-ores/iron.c",
        holding["facility work orders"]["mining company"]["product"]);
}
