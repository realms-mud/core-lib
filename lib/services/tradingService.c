//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

virtual inherit "/lib/services/trading-sub-services/market-cargo.c";
virtual inherit "/lib/services/trading-sub-services/market-displays.c";
virtual inherit "/lib/services/trading-sub-services/contracts.c";
virtual inherit "/lib/services/trading-sub-services/contract-delivery.c";
virtual inherit "/lib/services/trading-sub-services/local-market-orders.c";
virtual inherit
    "/lib/services/trading-sub-services/recurring-local-market-orders.c";
virtual inherit "/lib/services/trading-sub-services/trade-orders.c";
virtual inherit "/lib/services/trading-sub-services/market-quotes.c";
virtual inherit "/lib/services/trading-sub-services/trader-finance.c";
virtual inherit "/lib/services/trading-sub-services/trader-onboarding.c";
virtual inherit "/lib/services/trading-sub-services/trading-catalog.c";
virtual inherit "/lib/services/trading-sub-services/port-registry.c";
virtual inherit "/lib/services/trading-sub-services/contract-offers.c";

/////////////////////////////////////////////////////////////////////////////
public nomask void create()
{
    if (!sizeof(this_object()->getAvailablePorts()))
    {
        string *portFiles = get_dir(
            "/lib/modules/domains/trading/ports/*.c", 0x10) -
            ({ "/lib/modules/domains/trading/ports/.",
                "/lib/modules/domains/trading/ports/.." });
        foreach (string portFile in portFiles)
        {
            object port = load_object(portFile);
            if (objectp(port) && port->isPort())
            {
                this_object()->registerPort(port);
            }
        }
    }
}
