//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/modules/research/knowledgeResearchItem.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    addSpecification("name", "Credit Management");
    addSpecification("source", "trading");
    addSpecification("description", "This research covers assessing "
        "repayment risk and documenting obligations. It does not grant "
        "credit or change any financial limit.");
    addSpecification("research type", "points");
    addSpecification("research cost", 1);
}
