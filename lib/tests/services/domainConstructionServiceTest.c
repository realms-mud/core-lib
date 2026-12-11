//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object DomainService;
object Worker;
mapping Holdings;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "componentData" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    DomainService = getService("domain");
    Player->addPlayerHolding("argalach castle");
    Worker = Player->addHenchman("argalach castle", ([
        "name": "Construction Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    Holdings = Player->snapshotDomainsForTest()["holdings"];
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private mapping componentData()
{
    return ([
        "assigned workers": ([
            "stonemason": ([
                Worker->rosterId(): ([
                    "worker id": Worker->rosterId(),
                    "object": Worker
                ])
            ])
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
void ProjectWorkerReservationIsAtomicAndReleasable()
{
    mapping component = componentData();
    mapping project = ([
        "construction started": time(),
        "assigned workers": component["assigned workers"]
    ]);

    ExpectTrue(DomainService->domainProjectWorkersAreAvailable(Player,
        component, Holdings));
    ExpectTrue(DomainService->reserveDomainProjectWorkers(Player,
        "argalach castle", "keep", project));
    ExpectEq("pending project", Worker->activity());
    ExpectFalse(DomainService->domainProjectWorkersAreAvailable(Player,
        component, Holdings));

    DomainService->releaseDomainProjectWorkers(Player, "argalach castle",
        "keep", project);
    ExpectEq("idle", Worker->activity());
    ExpectTrue(DomainService->domainProjectWorkersAreAvailable(Player,
        component, Holdings));
}

/////////////////////////////////////////////////////////////////////////////
void ExistingProjectReferencePreventsWorkerReuse()
{
    string rosterId = Worker->rosterId();
    Holdings["argalach castle"]["pending projects"] = ([
        "keep": ([
            "assigned workers": ([
                "stonemason": ([
                    rosterId: (["worker id": rosterId])
                ])
            ])
        ])
    ]);

    ExpectFalse(DomainService->domainProjectWorkersAreAvailable(Player,
        componentData(), Holdings));
}

