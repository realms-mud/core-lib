//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseSavedWorkerDuty(mapping domainData,
    string workerId, string duty, string reference)
{
    int ret = -1;
    mapping henchmen = mappingp(domainData) ?
        domainData["henchmen"] : 0;

    if (mappingp(henchmen) && stringp(workerId) && sizeof(workerId) &&
        stringp(duty) && sizeof(duty) && stringp(reference) &&
        sizeof(reference))
    {
        foreach (string location in m_indices(henchmen))
        {
            mapping workers = henchmen[location];
            if (ret == -1 && mappingp(workers) &&
                member(workers, workerId))
            {
                ret = 0;
                mapping record = workers[workerId];
                object worker = clone_object(
                    "/lib/realizations/henchman.c");
                mixed errors = 0;

                if (mappingp(record) && record["record version"] == 1 &&
                    stringp(record["follower data"]))
                {
                    errors = catch(worker->restoreFollowerData(
                        record["follower data"]); nolog);
                }
                else
                {
                    errors = "Invalid saved worker record.";
                }

                if (!errors)
                {
                    int released = 0;
                    errors = catch(released = worker->releaseDuty(duty,
                        reference); nolog);
                    if (!errors && released)
                    {
                        record["follower data"] = worker->getFollowerData();
                        workers[workerId] = record;
                        henchmen[location] = workers;
                        ret = 1;
                    }
                }
                if (objectp(worker))
                {
                    destruct(worker);
                }
            }
        }
    }
    return ret;
}
