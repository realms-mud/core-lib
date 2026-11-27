//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/features/baseFeature.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    Name("physic herb beds");
    addAlias("medicinal herb beds");
    addDescriptionTemplate("narrow beds of labeled medicinal herbs");
    addNearDarkDescriptionTemplate("low rows behind a stone wall");
    addLowLightDescriptionTemplate("narrow beds marked with small labels");
    addDimLightDescriptionTemplate("orderly beds of medicinal herbs");
    addSomeLightDescriptionTemplate(
        "labeled beds of medicinal herbs, carefully spaced for tending");
    addItemTemplate("Miral's beds hold himichel and caranach, each "
        "labeled with the plant's use and the date it was last gathered. "
        "The low bed beside the old grate stays damp after rain.");
}
