//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved.
// See the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("weather test marker");
    addDescriptionTemplate("a marker");
    addItemTemplate("a carved marker");
    addWeatherDescription("rain", ({ ", streaked by falling rain" }));
    addWeatherDescription("snow", ({ ", fringed by falling snow" }));

    addDescriptionTemplate("a broken marker", "broken");
    addWeatherDescription("rain", ({ ", rain pooling in the cracks" }),
        "broken");
}