//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object DomainService;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    DomainService = getService("domain");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
}

/////////////////////////////////////////////////////////////////////////////
void CampaignUnitsRequireActiveCommittedProviders()
{
    mapping provider = ([
        "type": "domain section",
        "holding": "argalach castle",
        "section": "keep",
        "blueprint": "Tall Square Stone Keep"
    ]);
    mapping holdings = ([
        "argalach castle": ([
            "upgrades": ([
                "keep": ([
                    "selected sections": ([
                        "keep": ([
                            "selection": "Tall Square Stone Keep"
                        ])
                    ])
                ])
            ])
        ])
    ]);
    mapping unit = ([
        "status": "stationed",
        "strength": 5,
        "troop type": "knight",
        "home provider": provider,
        "station": provider
    ]);

    ExpectTrue(DomainService->validDomainCampaignUnit(holdings,
        "argalach castle", unit, "stationed"));
    holdings["argalach castle"]["upgrades"]["keep"]
        ["selected sections"]["keep"]["selection"] = "Outdated Keep";
    ExpectFalse(DomainService->validDomainCampaignUnit(holdings,
        "argalach castle", unit, "stationed"));
}
