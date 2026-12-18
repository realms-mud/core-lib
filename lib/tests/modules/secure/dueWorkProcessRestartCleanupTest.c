//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Database;
object DataAccess;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    setRestoreCaller(this_object());
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database->PrepDatabase();

    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    DataAccess->savePlayerData(Database->Gorthaur());
    DataAccess->savePlayerData(Database->GetWizardOfLevel("elder"));
}

/////////////////////////////////////////////////////////////////////////////
void TearDown()
{
    if (objectp(DataAccess))
    {
        destruct(DataAccess);
    }
    if (objectp(Database))
    {
        destruct(Database);
    }
}

/////////////////////////////////////////////////////////////////////////////
void RestoresTheQAPlayerBaseline()
{
    mapping gorthaur = DataAccess->getPlayerData("gorthaur");
    mapping elder = DataAccess->getPlayerData("elder");
    mapping holdings = mappingp(gorthaur["holdings"]) ?
        gorthaur["holdings"] : ([]);
    mapping holding = mappingp(holdings["eledhel trading post"]) ?
        holdings["eledhel trading post"] : ([]);
    mapping pendingProjects = mappingp(holding["pending projects"]) ?
        holding["pending projects"] : ([]);

    ExpectEq("gorthaur", gorthaur["name"]);
    ExpectEq("elder", elder["name"]);
    ExpectFalse(member(pendingProjects, "storehouse"),
        "Cleanup removes the fresh-process construction fixture");
}
