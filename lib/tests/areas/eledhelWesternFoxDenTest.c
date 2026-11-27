//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

/////////////////////////////////////////////////////////////////////////////
void FoxDenEntranceHasTheFoxsBreathClues()
{
    object entrance =
        load_object("/areas/eledhel/west-rural-two/fox-den/0x0.c");
    string description = implode(explode(entrance->long(), "\n"), " ");

    ExpectTrue(strstr(description, "warm draught") >= 0,
        "entrance describes a warm draught");
    ExpectTrue(strstr(description, "most noticeable in winter") >= 0,
        "entrance notes the winter contrast");
    ExpectTrue(strstr(description, "low moan") >= 0,
        "entrance describes the low moan");
    ExpectTrue(strstr(description, "wind moves") >= 0,
        "entrance describes the wind moving through");
}

/////////////////////////////////////////////////////////////////////////////
void FoxDenInnerChamberHintsAtTheSealedStoneFace()
{
    object chamber =
        load_object("/areas/eledhel/west-rural-two/fox-den/1x1.c");
    string description = chamber->long();

    ExpectTrue(strstr(description, "too smooth and square") >= 0);
    ExpectTrue(strstr(description, "remains sealed") >= 0);
    ExpectTrue(strstr(description, "nothing opens here") >= 0);
}
